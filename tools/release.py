#!/usr/bin/env python3
from __future__ import annotations

import argparse
import datetime
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools" / "harness"))

from gowc_harness import runner

RELEASE_DIR = ROOT / "build" / "release"
CMAKE_DIR = RELEASE_DIR / "cmake"
CMAKELISTS = ROOT / "CMakeLists.txt"
CARGO_TOML = ROOT / "launcher" / "Cargo.toml"
CARGO_LOCK = ROOT / "launcher" / "Cargo.lock"
SDL2_LIB = ROOT / "third_party" / "sdl2" / "lib" / "libSDL2.a"
EXES = ("gowc-launcher.exe", "gamesel.exe", "gow1.exe", "gow2.exe")
EXTRA_FILES = ("LICENSE",)
TARGETS = ("gow1", "gow2", "gamesel", "launcher")
SMOKE_SCENARIOS = ("smoke_gow1.json", "smoke_gow2.json", "screenshot_title.json", "gamesel_settings.json")
VERSION_RE = re.compile(r"^\d+\.\d+\.\d+$")

_CMAKE_VERSION = re.compile(r'^(set\(GOWC_VERSION ")([^"]+)("\))', re.M)
_TOML_VERSION = re.compile(r'(\[package\][^\[]*?^version = ")([^"]+)(")', re.M | re.S)
_LOCK_VERSION = re.compile(r'(^name = "gowc-launcher"\r?\nversion = ")([^"]+)(")', re.M)
_VERSION_FILES = ((CMAKELISTS, _CMAKE_VERSION), (CARGO_TOML, _TOML_VERSION), (CARGO_LOCK, _LOCK_VERSION))


class ReleaseError(Exception):
    pass


def say(msg: str) -> None:
    print(f"[release] {msg}", flush=True)


def package_name(version: str) -> str:
    return f"gowc-pc-{version}-windows-x64"


def read_versions(files=_VERSION_FILES) -> dict[str, str]:
    found = {}
    for path, pattern in files:
        m = pattern.search(path.read_text(encoding="utf-8"))
        if not m:
            raise ReleaseError(f"no version found in {path.relative_to(ROOT)}")
        found[path.relative_to(ROOT).as_posix()] = m.group(2)
    return found


def current_version(files=_VERSION_FILES) -> str:
    found = read_versions(files)
    values = set(found.values())
    if len(values) != 1:
        raise ReleaseError("versions disagree: " + ", ".join(f"{k}={v}" for k, v in found.items()))
    return values.pop()


def set_version(version: str, files=_VERSION_FILES) -> None:
    if not VERSION_RE.match(version):
        raise ReleaseError(f"version must look like 1.2.3, not {version!r}")
    for path, pattern in files:
        text = path.read_bytes().decode("utf-8")
        new, n = pattern.subn(lambda m: m.group(1) + version + m.group(3), text, count=1)
        if n != 1:
            raise ReleaseError(f"no version found in {path.relative_to(ROOT)}")
        path.write_bytes(new.encode("utf-8"))


def git(*args: str, check: bool = True) -> str:
    res = subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True)
    if check and res.returncode != 0:
        raise ReleaseError(f"git {' '.join(args)} failed: {res.stderr.strip()}")
    return res.stdout.strip()


def local_path_needles(env=None, root: Path = ROOT) -> list[bytes]:
    env = os.environ if env is None else env
    raw = [str(root)]
    for key in ("USERPROFILE", "HOME", "CARGO_HOME", "RUSTUP_HOME", "TEMP"):
        if env.get(key):
            raw.append(env[key])
    needles = set()
    for s in raw:
        for form in (s, s.replace("\\", "/"), s.replace("/", "\\")):
            low = form.lower()
            needles.add(low.encode("utf-8"))
            needles.add(low.encode("utf-16-le"))
    return sorted(needles, key=len, reverse=True)


def find_local_paths(data: bytes, needles: list[bytes]) -> list[str]:
    low = data.lower()
    hits = []
    for n in needles:
        i = low.find(n)
        if i >= 0:
            snippet = data[max(0, i - 8): i + len(n) + 40]
            hits.append(snippet.decode("utf-8", "replace").replace("\x00", ""))
    return hits


def is_system_dll(name: str, system_dir: Path) -> bool:
    low = name.lower()
    return low.startswith(("api-ms-win-", "ext-ms-win-")) or (system_dir / name).is_file()


def dll_imports(objdump: str, exe: Path) -> list[str]:
    out = subprocess.run([objdump, "-p", str(exe)], capture_output=True, text=True, check=True).stdout
    return sorted({m.group(1) for m in re.finditer(r"DLL Name:\s*(\S+)", out)})


def toolchain() -> dict:
    tc = runner.find_windows_toolchain()
    if not tc["ok"]:
        raise ReleaseError(f"no CLANG64 toolchain: {tc['error']}")
    return tc


def check_tree(allow_dirty: bool) -> bool:
    dirty = bool(git("status", "--porcelain"))
    if dirty and not allow_dirty:
        raise ReleaseError("the working tree has changes; commit them first (or pass --allow-dirty for a trial build)")
    return dirty


def cache_found(key: str) -> bool:
    value = runner._cmake_cache_value(CMAKE_DIR / "CMakeCache.txt", key) or ""
    return bool(value) and not value.endswith("NOTFOUND")


def configure_and_build(tc: dict) -> None:
    tools = tc["tools"]
    env = dict(os.environ)
    env["PATH"] = str(tc["bin_dir"]) + os.pathsep + env.get("PATH", "")
    if CMAKE_DIR.exists():
        shutil.rmtree(CMAKE_DIR)
    cfg = [
        str(tools["cmake"]), "-S", str(ROOT), "-B", str(CMAKE_DIR), "-G", "Ninja",
        "-DCMAKE_BUILD_TYPE=Release",
        f"-DCMAKE_CXX_COMPILER={runner._cmake_path(str(tools['clang++']))}",
        f"-DCMAKE_MAKE_PROGRAM={runner._cmake_path(str(tools['ninja']))}",
    ]
    if tools.get("windres"):
        cfg.append(f"-DCMAKE_RC_COMPILER={runner._cmake_path(str(tools['windres']))}")
    say("configure (Release) in build/release/cmake")
    subprocess.run(cfg, cwd=ROOT, env=env, check=True, stdout=subprocess.DEVNULL)
    if not cache_found("GOWC_SDL2_STATIC"):
        raise ReleaseError("CMake did not find SDL2; build it into third_party/sdl2 (third_party/README.md)")
    if not cache_found("GOWC_CARGO"):
        raise ReleaseError("CMake did not find cargo, so the launcher cannot be built")
    say("build " + " ".join(TARGETS))
    subprocess.run([str(tools["cmake"]), "--build", str(CMAKE_DIR), "--target", *TARGETS], cwd=ROOT, env=env,
                   check=True)


def make_package(version: str) -> tuple[Path, Path]:
    name = package_name(version)
    folder = RELEASE_DIR / name
    zip_path = RELEASE_DIR / f"{name}.zip"
    if folder.exists():
        shutil.rmtree(folder)
    folder.mkdir(parents=True)
    for exe in EXES:
        shutil.copy2(CMAKE_DIR / exe, folder / exe)
    for extra in EXTRA_FILES:
        shutil.copy2(ROOT / extra, folder / extra)
    zip_path.unlink(missing_ok=True)
    with zipfile.ZipFile(zip_path, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for f in sorted(folder.iterdir()):
            z.write(f, f.name)
    return folder, zip_path


def check_package(folder: Path, tc: dict) -> None:
    needles = local_path_needles()
    objdump = str(Path(tc["bin_dir"]) / "llvm-objdump.exe")
    system_dir = Path(os.environ.get("SystemRoot", r"C:\Windows")) / "System32"
    problems = []
    for exe in EXES:
        data = (folder / exe).read_bytes()
        for hit in find_local_paths(data, needles):
            problems.append(f"{exe} holds a local path: {hit!r}")
        for dll in dll_imports(objdump, folder / exe):
            if not is_system_dll(dll, system_dir):
                problems.append(f"{exe} needs {dll}, which Windows does not have")
    if problems:
        raise ReleaseError("package check failed:\n  " + "\n  ".join(problems))
    say("package check: no local paths, only Windows DLLs")


def smoke(folder: Path) -> None:
    env = dict(os.environ)
    env[runner.EXE_DIR_VAR] = str(folder)
    scen = [str(ROOT / "tools" / "harness" / "scenarios" / s) for s in SMOKE_SCENARIOS]
    out = RELEASE_DIR / "smoke"
    if out.exists():
        shutil.rmtree(out)
    say(f"smoke test the packaged exes ({len(scen)} scenarios)")
    res = subprocess.run([sys.executable, str(ROOT / "tools" / "harness" / "gowc-harness"), "suite", *scen,
                          "--out-dir", str(out)], cwd=ROOT, env=env, stdout=subprocess.DEVNULL)
    if res.returncode != 0:
        raise ReleaseError(f"smoke test failed; see {out / 'report.md'}")
    say(f"smoke test passed; pictures in {out}")


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def manifest_path(version: str) -> Path:
    return RELEASE_DIR / f"{package_name(version)}.json"


def cmd_version(args) -> int:
    for k, v in read_versions().items():
        print(f"{k}: {v}")
    print(current_version())
    return 0


def cmd_bump(args) -> int:
    old = current_version()
    set_version(args.version)
    say(f"version {old} -> {args.version} in {', '.join(read_versions())}")
    return 0


def cmd_build(args) -> int:
    version = current_version()
    dirty = check_tree(args.allow_dirty)
    if not SDL2_LIB.is_file():
        raise ReleaseError("third_party/sdl2 is missing; build SDL2 first (third_party/README.md)")
    tc = toolchain()
    commit = git("rev-parse", "HEAD")
    configure_and_build(tc)
    folder, zip_path = make_package(version)
    check_package(folder, tc)
    if args.no_smoke:
        say("smoke test skipped")
    else:
        smoke(folder)
    digest = sha256(zip_path)
    manifest = {
        "version": version,
        "commit": commit,
        "dirty": dirty,
        "smoke": not args.no_smoke,
        "zip": zip_path.name,
        "sha256": digest,
        "built": datetime.datetime.now(datetime.timezone.utc).isoformat(timespec="seconds"),
    }
    manifest_path(version).write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    say(f"{zip_path.relative_to(ROOT)} ({zip_path.stat().st_size} bytes)")
    say(f"sha256 {digest}")
    say(f"commit {commit[:7]}{' (dirty tree: not publishable)' if dirty else ''}")
    return 0


def cmd_publish(args) -> int:
    version = current_version()
    tag = f"v{version}"
    mpath = manifest_path(version)
    if not mpath.is_file():
        raise ReleaseError(f"no package for {version}; run `python tools/release.py build` first")
    manifest = json.loads(mpath.read_text(encoding="utf-8"))
    zip_path = RELEASE_DIR / manifest["zip"]
    head = git("rev-parse", "HEAD")
    if manifest["dirty"]:
        raise ReleaseError("the package was built from a dirty tree; commit and build again")
    if not manifest["smoke"]:
        raise ReleaseError("the package was built without the smoke test; build again without --no-smoke")
    if manifest["commit"] != head:
        raise ReleaseError(f"the package is from {manifest['commit'][:7]}, HEAD is {head[:7]}; build again")
    if sha256(zip_path) != manifest["sha256"]:
        raise ReleaseError(f"{zip_path.name} changed since it was built; build again")
    check_tree(False)
    notes = Path(args.notes)
    if not notes.is_file() or not notes.read_text(encoding="utf-8").strip():
        raise ReleaseError(f"release notes {notes} are missing or empty")
    git("fetch", "--quiet", "origin")
    if git("rev-parse", "origin/main") != head:
        raise ReleaseError("HEAD is not origin/main; push first")
    if git("ls-remote", "--tags", "origin", f"refs/tags/{tag}"):
        raise ReleaseError(f"tag {tag} already exists on GitHub; bump the version")
    if not shutil.which("gh"):
        raise ReleaseError("the GitHub CLI (gh) is not on PATH")
    cmd = ["gh", "release", "create", tag, str(zip_path), "--target", head, "--title", tag,
           "--notes-file", str(notes)]
    if args.prerelease:
        cmd.append("--prerelease")
    say(f"publish {tag} at {head[:7]} with {zip_path.name}")
    subprocess.run(cmd, cwd=ROOT, check=True)
    view = subprocess.run(["gh", "release", "view", tag, "--json", "url,assets"], cwd=ROOT, capture_output=True,
                          text=True, check=True).stdout
    info = json.loads(view)
    digests = {a["name"]: a.get("digest", "") for a in info.get("assets", [])}
    if digests.get(zip_path.name, "").removeprefix("sha256:") != manifest["sha256"]:
        raise ReleaseError(f"GitHub's digest for {zip_path.name} does not match: {digests}")
    git("fetch", "--quiet", "--tags", "origin")
    say(f"published {info['url']}")
    return 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(prog="release.py", description="build, check and publish a release of the port")
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("version", help="show the version in CMakeLists.txt, Cargo.toml and Cargo.lock").set_defaults(
        fn=cmd_version)
    b = sub.add_parser("bump", help="set the version in all three files")
    b.add_argument("version")
    b.set_defaults(fn=cmd_bump)
    p = sub.add_parser("build", help="clean Release build, package, check and smoke test into build/release")
    p.add_argument("--allow-dirty", action="store_true", help="build with uncommitted changes (not publishable)")
    p.add_argument("--no-smoke", action="store_true", help="skip the smoke test (not publishable)")
    p.set_defaults(fn=cmd_build)
    u = sub.add_parser("publish", help="tag v<version> and publish the built package on GitHub")
    u.add_argument("--notes", required=True, help="Markdown file with the release notes")
    u.add_argument("--prerelease", action="store_true")
    u.set_defaults(fn=cmd_publish)
    args = ap.parse_args(argv)
    try:
        return args.fn(args)
    except ReleaseError as exc:
        print(f"[release] error: {exc}", file=sys.stderr)
        return 1
    except subprocess.CalledProcessError as exc:
        print(f"[release] error: {' '.join(map(str, exc.cmd))} exited with {exc.returncode}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
