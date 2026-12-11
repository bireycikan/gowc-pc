import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SI = os.path.join(ROOT, 'src', 'gow2', 'boot', 'static_init.cpp')
TAG = re.compile(r'@gow2(?:-inline)?\s+([0-9a-fA-F]{8})')
FUNC = re.compile(r'^(static\s+)?[\w:<>,\s\*&]*?\b([A-Za-z_]\w*)\s*\(\s*\)')


CODE = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|' + r"'(?:\\.|[^'\\])*'", re.S)
TOKS = re.compile(r'namespace\s*([\w:]*)\s*\{|\{|\}')


def namespaces_at(src):
    stack = []
    for m in TOKS.finditer(CODE.sub(' ', src)):
        t = m.group(0)
        if t == '}':
            if stack:
                stack.pop()
        else:
            stack.append(m.group(1) if t.startswith('namespace') else None)
    return [x for x in stack if x is not None]


def find_defs(want):
    out = {}
    for d, _, fs in os.walk(os.path.join(ROOT, 'src')):
        if os.path.basename(d) == 'gen':
            continue
        for f in fs:
            p = os.path.join(d, f)
            if not f.endswith('.cpp') or os.path.samefile(p, SI):
                continue
            text = open(p, encoding='utf-8', errors='replace').read()
            if '@gow2' not in text:
                continue
            lines = text.split('\n')
            pos = 0
            for i, l in enumerate(lines):
                hits = [a.lower() for a in TAG.findall(l) if a.lower() in want and '-inline' not in l.split(a)[0][-9:]]
                if hits and '//' in l and not l.split('//')[0].strip():
                    for j in range(i + 1, min(i + 4, len(lines))):
                        s = lines[j].strip()
                        if not s or s.startswith('//'):
                            continue
                        m = FUNC.match(s)
                        if m:
                            before = text[:pos]
                            stack = namespaces_at(before)
                            anon = '' in stack
                            ns = '::'.join(x for x in stack if x)
                            for a in hits:
                                out.setdefault(a, (ns, m.group(2), bool(m.group(1)) or anon, os.path.relpath(p, ROOT)))
                        break
                pos += len(l) + 1
    return out


EXTERN_C = '\nextern "C" {\n'
LINKED = re.compile(r'^    ::[\w:]+\(\);   // @gow2(?:-open)? ([0-9a-f]{8})\b', re.M)


def link_entry(text, a, ns, fn):
    q = '::' + ns + '::' + fn if ns else '::' + fn
    text = re.sub(r'^    fn_%s\(\);.*$' % a, '    %s();   // @gow2 %s' % (q, a), text, flags=re.M)
    text = text.replace('void fn_%s();\n' % a, '')
    decl = 'namespace %s { void %s(); }\n' % (ns, fn) if ns else 'void %s();\n' % fn
    if decl not in text:
        k = text.index(EXTERN_C)
        text = text[:k].rstrip('\n') + '\n' + decl + text[k:]
    return text


def unlink_entry(text, a):
    text = re.sub(r'^    ::[\w:]+\(\);   // @gow2(?:-open)? %s\b.*$' % a, '    fn_%s();' % a, text, flags=re.M)
    decl = 'void fn_%s();\n' % a
    if decl not in text:
        k = text.index(EXTERN_C) + len(EXTERN_C)
        text = text[:k] + decl + text[k:]
    return text


def main():
    text = open(SI, encoding='utf-8').read()
    calls = re.findall(r'^    fn_([0-9a-f]{8})\(\);', text, re.M)
    defs = find_defs(set(calls))
    n = 0
    for a in calls:
        if a not in defs:
            continue
        ns, fn, hidden, path = defs[a]
        if hidden:
            print('not relinked (static / anonymous namespace): %s %s::%s in %s' % (a, ns, fn, path))
            continue
        print('relink %s -> %s::%s (%s)' % (a, ns, fn, path))
        text = link_entry(text, a, ns, fn)
        n += 1
    linked = LINKED.findall(text)
    still = find_defs(set(linked))
    for a in linked:
        if a in still and not re.search(r'^    ::[\w:]+\(\);   // @gow2-open %s\b' % a, text, re.M):
            continue
        print('unlink %s (not tagged @gow2 outside static_init.cpp now)' % a)
        text = unlink_entry(text, a)
        n += 1
    if '--apply' in sys.argv and n:
        open(SI, 'w', encoding='utf-8', newline='\n').write(text)
    print('%d initializers %s' % (n, 'relinked' if '--apply' in sys.argv else 'to relink (dry run)'))


if __name__ == '__main__':
    main()
