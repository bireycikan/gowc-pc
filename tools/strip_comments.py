import argparse
import ast
import io
import os
import re
import subprocess
import sys
import tokenize
from dataclasses import dataclass

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

TAG = re.compile(
    r'@(?:lib\s+(?:gow1|gow2|gamesel)(?:-open)?\s+[0-9a-fA-F]{8}(?:[ \t]+[A-Za-z_]\w*)?'
    r'|(?:gow1|gow2|gamesel)(?:-inline|-open|-twin)?\s+[0-9a-fA-F]{8}'
    r'|sdk\s+[A-Za-z_]\w*'
    r'|spu\s+\w+\s+[0-9a-fA-F]+(?:\.\.[0-9a-fA-F]+)?)')
OFFSET = re.compile(r'\+?0x[0-9a-fA-F]+(?:\s*(?:/|\.\.)\s*\+?0x[0-9a-fA-F]+)?(?=\s|$)')
RAW_PREFIXES = {'R', 'u8R', 'uR', 'UR', 'LR'}
FUNCTION_TAIL = {'const', 'noexcept', 'override', 'final', 'mutable', 'volatile', '&', 'try'}
RECORD_KEYWORDS = {'struct', 'class', 'union'}
GONE = '\x00'

KINDS = {
    '.cpp': 'cpp', '.h': 'cpp', '.inc': 'cpp',
    '.java': 'java',
    '.rc': 'rc',
    '.py': 'py',
    '.cmake': 'cmake',
    '.ps1': 'ps1',
    '.bat': 'bat', '.cmd': 'bat',
    '.manifest': 'xml', '.xml': 'xml',
}


@dataclass
class Comment:
    start: int
    end: int
    text: str
    block: bool = False
    scope: str = 'file'
    replacement: str | None = None


def kind_of(path):
    name = os.path.basename(path)
    if name == 'CMakeLists.txt':
        return 'cmake'
    if name == '.gitignore':
        return 'gitignore'
    return KINDS.get(os.path.splitext(name)[1].lower())


def scope_files(root=ROOT):
    listed = subprocess.run(['git', 'ls-files'], cwd=root, capture_output=True, text=True, check=True).stdout
    return [f for f in listed.splitlines()
            if kind_of(f) and not f.startswith('third_party/') and '/gen/' not in f]


def is_word(ch):
    return ch.isalnum() or ch == '_'


def line_end(src, i):
    j = src.find('\n', i)
    if j < 0:
        j = len(src)
    if j > i and src[j - 1] == '\r':
        j -= 1
    return j


def classify(header, parent):
    if not header:
        return 'init' if parent == 'init' else 'other'
    if header[-1] == '=':
        return 'init'
    if 'enum' in header or 'namespace' in header or header[0] == 'extern':
        return 'other'
    if ')' in header:
        rest = header[len(header) - header[::-1].index(')'):]
        if all(t in FUNCTION_TAIL for t in rest) or '->' in ''.join(rest):
            return 'other'
    if RECORD_KEYWORDS.intersection(header):
        return 'record'
    if parent == 'init':
        return 'init'
    last = header[-1]
    if last in ('else', 'do', 'try'):
        return 'other'
    if last == ']':
        depth = 0
        for k in range(len(header) - 1, -1, -1):
            depth += {']': 1, '[': -1}.get(header[k], 0)
            if depth == 0:
                before = header[k - 1] if k else ''
                return 'init' if is_word(before[:1]) and before != 'return' else 'other'
        return 'other'
    if is_word(last[:1]) or last == '>':
        return 'init'
    return 'other'


def lex_c(src, raw_strings=True):
    comments = []
    scopes = []
    header = []
    n = len(src)
    i = 0
    line_begin = True
    directive = False
    while i < n:
        c = src[i]
        if c == '\n':
            if directive and src[i - 1] != '\\' and src[i - 2:i] != '\\\r':
                directive = False
            line_begin = True
            i += 1
            continue
        if c in ' \t\r\f\v':
            i += 1
            continue
        if c == '#' and line_begin:
            directive = True
            line_begin = False
            i += 1
            continue
        line_begin = False
        if src.startswith('//', i):
            j = i
            while True:
                end = line_end(src, j)
                if src[i:end].endswith('\\') and end < n:
                    j = src.find('\n', end) + 1
                    continue
                break
            comments.append(Comment(i, end, src[i:end], scope=scopes[-1] if scopes else 'file'))
            i = end
            continue
        if src.startswith('/*', i):
            end = src.find('*/', i + 2)
            end = n if end < 0 else end + 2
            comments.append(Comment(i, end, src[i:end], block=True, scope=scopes[-1] if scopes else 'file'))
            i = end
            continue
        if is_word(c) and not c.isdigit():
            j = i + 1
            while j < n and is_word(src[j]):
                j += 1
            word = src[i:j]
            if j < n and src[j] == '"' and raw_strings and word in RAW_PREFIXES:
                open_paren = src.find('(', j + 1)
                close = src.find(')' + src[j + 1:open_paren] + '"', open_paren)
                i = n if close < 0 else close + open_paren - j + 1
                if not directive:
                    header.append('"')
                continue
            if not directive:
                header.append(word)
            i = j
            continue
        if c.isdigit() or (c == '.' and i + 1 < n and src[i + 1].isdigit()):
            j = i + 1
            while j < n:
                ch = src[j]
                if is_word(ch) or ch == '.':
                    j += 1
                elif ch == "'" and j + 1 < n and is_word(src[j + 1]):
                    j += 2
                elif ch in '+-' and src[j - 1] in 'eEpP':
                    j += 1
                else:
                    break
            if not directive:
                header.append('0')
            i = j
            continue
        if c in '"\'':
            j = i + 1
            while j < n and src[j] != c and src[j] != '\n':
                j += 2 if src[j] == '\\' else 1
            i = j + 1
            if not directive:
                header.append('"')
            continue
        i += 1
        if directive:
            continue
        if c == ';':
            header = []
        elif c == '{':
            scopes.append(classify(header, scopes[-1] if scopes else 'file'))
            header = []
        elif c == '}':
            if scopes:
                scopes.pop()
            header = []
        else:
            header.append(c)
    return comments


def has_code_before(src, pos):
    start = src.rfind('\n', 0, pos) + 1
    return src[start:pos].strip() != ''


def decide_cpp(src, cm):
    body = cm.text[2:-2] if cm.block else cm.text[2:]
    tags = [m.group(0) for m in TAG.finditer(body)]
    if tags:
        return '/* ' + ' '.join(tags) + ' */' if cm.block else '// ' + ' '.join(tags)
    if cm.block:
        return None
    if body.strip().startswith('PC:'):
        return cm.text
    if cm.scope in ('record', 'init') and has_code_before(src, cm.start):
        m = OFFSET.match(body.strip())
        if m:
            return '// ' + m.group(0)
    return None


def comments_c(src, kind):
    comments = lex_c(src, raw_strings=kind == 'cpp')
    for cm in comments:
        if kind == 'cpp':
            cm.replacement = decide_cpp(src, cm)
        elif kind == 'java' and cm.text.startswith('//@'):
            cm.replacement = cm.text
    return comments


def offsets_of(src):
    offs = [0]
    for line in src.splitlines(keepends=True):
        offs.append(offs[-1] + len(line))
    return offs


def comments_py(src):
    offs = offsets_of(src)
    lines = src.splitlines(keepends=True)
    comments = []
    for tok in tokenize.generate_tokens(io.StringIO(src).readline):
        if tok.type == tokenize.COMMENT:
            start = offs[tok.start[0] - 1] + tok.start[1]
            comments.append(Comment(start, start + len(tok.string), tok.string))

    def char_offset(row, byte_col):
        return offs[row - 1] + len(lines[row - 1].encode('utf-8', 'surrogateescape')[:byte_col]
                                   .decode('utf-8', 'surrogateescape'))

    for node in ast.walk(ast.parse(src)):
        if not isinstance(node, (ast.Module, ast.ClassDef, ast.FunctionDef, ast.AsyncFunctionDef)):
            continue
        first = node.body[0] if node.body else None
        if not (isinstance(first, ast.Expr) and isinstance(first.value, ast.Constant)
                and isinstance(first.value.value, str)):
            continue
        start = char_offset(first.lineno, first.col_offset)
        end = char_offset(first.end_lineno, first.end_col_offset)
        alone = len(node.body) == 1 and not isinstance(node, ast.Module)
        comments.append(Comment(start, end, src[start:end], block=True, replacement='pass' if alone else None))
    return sorted(comments, key=lambda cm: cm.start)


def comments_cmake(src):
    comments = []
    n = len(src)
    i = 0
    while i < n:
        c = src[i]
        bracket = re.compile(r'\[(=*)\[').match(src, i + 1 if c == '#' else i)
        if c == '#' and bracket:
            close = src.find(']' + bracket.group(1) + ']', bracket.end())
            end = n if close < 0 else close + len(bracket.group(1)) + 2
            comments.append(Comment(i, end, src[i:end], block=True))
            i = end
        elif c == '#':
            end = line_end(src, i)
            comments.append(Comment(i, end, src[i:end]))
            i = end
        elif c == '[' and bracket:
            close = src.find(']' + bracket.group(1) + ']', bracket.end())
            i = n if close < 0 else close + len(bracket.group(1)) + 2
        elif c == '"':
            j = i + 1
            while j < n and src[j] != '"':
                j += 2 if src[j] == '\\' else 1
            i = j + 1
        else:
            i += 1
    return comments


def comments_ps1(src):
    comments = []
    n = len(src)
    i = 0
    while i < n:
        c = src[i]
        if src.startswith('<#', i):
            close = src.find('#>', i + 2)
            end = n if close < 0 else close + 2
            comments.append(Comment(i, end, src[i:end], block=True))
            i = end
        elif c == '#':
            end = line_end(src, i)
            comments.append(Comment(i, end, src[i:end]))
            i = end
        elif src.startswith('@"', i) or src.startswith("@'", i):
            close = src.find('\n' + src[i + 1] + '@', i + 2)
            i = n if close < 0 else close + 3
        elif c == "'":
            j = i + 1
            while j < n and not (src[j] == "'" and src[j + 1:j + 2] != "'"):
                j += 2 if src[j] == "'" else 1
            i = j + 1
        elif c == '"':
            j = i + 1
            while j < n and src[j] != '"':
                j += 2 if src[j] == '`' else 1
            i = j + 1
        else:
            i += 1
    return comments


def comments_lines(src, pattern):
    comments = []
    for m in re.finditer(pattern, src, re.M | re.I):
        end = line_end(src, m.start(1))
        comments.append(Comment(m.start(1), end, src[m.start(1):end]))
    return comments


def comments_xml(src):
    comments = []
    for m in re.finditer(r'<!--.*?-->', src, re.S):
        comments.append(Comment(m.start(), m.end(), m.group(0), block=True))
    return comments


def find_comments(src, kind):
    if kind in ('cpp', 'java', 'rc'):
        return comments_c(src, kind)
    if kind == 'py':
        return comments_py(src)
    if kind == 'cmake':
        return comments_cmake(src)
    if kind == 'ps1':
        return comments_ps1(src)
    if kind == 'bat':
        return comments_lines(src, r'^[ \t]*((?:@[ \t]*)?rem(?:[ \t\r]|$).*|::.*)$')
    if kind == 'gitignore':
        return comments_lines(src, r'^[ \t]*(#.*)$')
    if kind == 'xml':
        return comments_xml(src)
    raise ValueError(kind)


def join_around(left, right):
    if right.strip() == '':
        return left.rstrip()
    if left.strip() == '':
        return left + right.lstrip()
    if is_word(left[-1:]) and is_word(right[:1]):
        return left + ' ' + right
    if left.endswith((' ', '\t')) and right.startswith((' ', '\t')):
        return left.rstrip(' \t') + ' ' + right.lstrip(' \t')
    if right[:1] in ')],;':
        return left.rstrip(' \t') + right
    return left + right


def rewrite(src, comments):
    parts = []
    pos = 0
    for cm in comments:
        parts.append(src[pos:cm.start])
        parts.append(GONE if cm.replacement is None else cm.replacement)
        pos = cm.end
    parts.append(src[pos:])
    out = []
    removed_since = False
    for line in ''.join(parts).splitlines(keepends=True):
        body = line.rstrip('\r\n')
        newline = line[len(body):]
        if GONE in body:
            if body.replace(GONE, '').strip() == '':
                removed_since = True
                continue
            while GONE in body:
                k = body.index(GONE)
                body = join_around(body[:k], body[k + 1:])
        if body.strip() == '' and removed_since:
            previous = out[-1].rstrip('\r\n').rstrip() if out else ''
            if not out or previous == '' or previous.endswith(('{', ':')):
                continue
        out.append(body + newline)
        removed_since = False
    if removed_since:
        while out and out[-1].strip() == '':
            out.pop()
    return ''.join(out)


def strip_text(src, kind):
    comments = find_comments(src, kind)
    return rewrite(src, comments), comments


def read(path):
    with open(path, encoding='utf-8', errors='surrogateescape', newline='') as f:
        return f.read()


def write(path, text):
    with open(path, 'w', encoding='utf-8', errors='surrogateescape', newline='') as f:
        f.write(text)


def report_lines(path, src, comments):
    offs = offsets_of(src)
    lines = []
    for cm in comments:
        if cm.replacement == cm.text:
            continue
        row = next(r for r in range(len(offs)) if offs[r + 1] > cm.start) + 1
        first = cm.text.splitlines()[0] if cm.text else ''
        more = ' (+%d lines)' % (cm.text.count('\n')) if '\n' in cm.text else ''
        action = 'remove' if cm.replacement is None else 'keep %s' % cm.replacement
        lines.append('%s:%d: %s | %s%s' % (path, row, action, first.strip(), more))
    return lines


RAW_TOKEN = re.compile(r"^(\S+)\s+'(.*)'\s+Loc=<")
RAW_SPACE = re.compile(r"(\\015|\\n|\\t|\\v|\\f| )*")


def parse_raw_tokens(dump):
    tokens = []
    for line in dump.splitlines():
        m = RAW_TOKEN.match(line)
        if not m:
            continue
        kind, spelling = m.groups()
        if kind == 'comment' or (kind == 'unknown' and RAW_SPACE.fullmatch(spelling)):
            continue
        tokens.append((kind, spelling))
    return tokens


def raw_tokens(path):
    done = subprocess.run(['clang++', '-x', 'c++', '-std=gnu++20', '-fsyntax-only', '-Xclang', '-dump-raw-tokens',
                           path], capture_output=True, text=True, encoding='utf-8', errors='replace')
    return parse_raw_tokens(done.stderr)


def python_shape(src):
    tree = ast.parse(src)
    for node in ast.walk(tree):
        if isinstance(node, (ast.Module, ast.ClassDef, ast.FunctionDef, ast.AsyncFunctionDef)) and node.body:
            first = node.body[0]
            if isinstance(first, ast.Expr) and isinstance(first.value, ast.Constant) \
                    and isinstance(first.value.value, str):
                node.body = node.body[1:] or [ast.Pass()]
    return ast.dump(tree)


def tags_of(src):
    return sorted(m.group(0) for m in TAG.finditer(src))


def check_file(rel, before, after, tmp):
    kind = kind_of(rel)
    if kind == 'py':
        return None if python_shape(before) == python_shape(after) else 'syntax tree differs'
    if kind != 'cpp':
        return None
    if tags_of(before) != tags_of(after):
        return 'address tags differ'
    paths = []
    for name, text in (('before', before), ('after', after)):
        path = os.path.join(tmp, name + '_' + rel.replace('/', '__'))
        write(path, text)
        paths.append(path)
    a, b = (raw_tokens(p) for p in paths)
    for p in paths:
        os.remove(p)
    if a == b:
        return None
    k = next((k for k, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
    return 'token %d differs: %s against %s' % (k, a[k:k + 2], b[k:k + 2])


def check_against(ref, paths):
    import tempfile
    from concurrent.futures import ThreadPoolExecutor

    def one(rel):
        before = subprocess.run(['git', 'show', '%s:%s' % (ref, rel)], cwd=ROOT, capture_output=True,
                                check=True).stdout.decode('utf-8', 'surrogateescape').replace('\r\n', '\n')
        after = read(os.path.join(ROOT, rel)).replace('\r\n', '\n')
        problem = check_file(rel, before, after, tmp)
        return '%s: %s' % (rel, problem) if problem else None

    with tempfile.TemporaryDirectory() as tmp, ThreadPoolExecutor(os.cpu_count() or 4) as pool:
        problems = [p for p in pool.map(one, paths) if p]
    checked = sum(kind_of(p) in ('cpp', 'py') for p in paths)
    print('\n'.join(problems))
    print('%d files checked, %d differ' % (checked, len(problems)))
    return 1 if problems else 0


def main(argv=None):
    parser = argparse.ArgumentParser(prog='strip_comments.py')
    parser.add_argument('paths', nargs='*')
    parser.add_argument('--apply', action='store_true')
    parser.add_argument('--report')
    parser.add_argument('--check-against', metavar='REF')
    args = parser.parse_args(argv)
    paths = args.paths or scope_files()
    if args.check_against:
        return check_against(args.check_against, paths)
    totals = {}
    report = []
    for rel in paths:
        path = os.path.join(ROOT, rel)
        kind = kind_of(rel)
        src = read(path)
        out, comments = strip_text(src, kind)
        t = totals.setdefault(kind, [0, 0, 0, 0])
        t[0] += 1
        t[1] += sum(cm.replacement is None for cm in comments)
        t[2] += sum(cm.replacement is not None and cm.replacement != cm.text for cm in comments)
        t[3] += sum(cm.replacement == cm.text for cm in comments)
        report.extend(report_lines(rel, src, comments))
        if args.apply and out != src:
            write(path, out)
    for kind, (files, removed, shortened, kept) in sorted(totals.items()):
        print('%-9s %5d files  %6d removed  %6d shortened  %6d kept' % (kind, files, removed, shortened, kept))
    if args.report:
        write(args.report, '\n'.join(report) + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
