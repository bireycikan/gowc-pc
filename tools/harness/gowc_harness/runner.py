#!/usr/bin/env python3
from __future__ import annotations

import argparse
import contextlib
import json
import os
import re
import shutil
import socket
import subprocess
import sys
import threading
import time
from pathlib import Path
from typing import Any, Iterable, Mapping

try:
    from . import crash as _crash
except ImportError:
    _pkg_parent = str(Path(__file__).resolve().parents[1])
    if _pkg_parent not in sys.path:
        sys.path.insert(0, _pkg_parent)
    from gowc_harness import crash as _crash

REPO_ROOT = Path(__file__).resolve().parents[3]
HARNESS_DIR = REPO_ROOT / "tools" / "harness"
BUILD_ROOT = REPO_ROOT / "build" / "harness"
CMAKE_DIR = BUILD_ROOT / "cmake"
RUN_ROOT = BUILD_ROOT / "run"
LOGS_DIR = BUILD_ROOT / "logs"
LOCAL_CONFIG_PATH = HARNESS_DIR / "harness.local.json"

DEFAULT_PORT = 28771
DEFAULT_SIZE = (1280, 720)
DEFAULT_SETTINGS_INI = (
    "; God of War Collection PC settings\r\n"
    "Fullscreen=0\r\n"
    "WindowWidth=1280\r\n"
    "WindowHeight=720\r\n"
    "VSync=0\r\n"
)

_SPAWNED_PROCS: dict[int, subprocess.Popen[Any]] = {}

_WIN_DRIVE_PREFIX_RE = re.compile(r"^[A-Za-z]:")
_PORT_LOCKS_GUARD = threading.Lock()
_PORT_LOCKS: dict[int, threading.Lock] = {}

def _state_path(port: int) -> Path:
    return BUILD_ROOT / f"state-{int(port)}.json"


def _log_path(game: str, port: int) -> Path:
    return LOGS_DIR / f"{game}-{int(port)}.log"


def _run_dir(game: str, port: int = DEFAULT_PORT) -> Path:
    port_i = int(port)
    name = game if port_i == DEFAULT_PORT else f"{game}-{port_i}"
    return RUN_ROOT / name


DEV_GOWC_INI_PATH = REPO_ROOT / "build" / "gowc.ini"


def _launcher_gowc_ini_path(env: Mapping[str, str] | None = None) -> Path:
    env_map = os.environ if env is None else env
    for var in ("LOCALAPPDATA", "APPDATA"):
        base = env_map.get(var, "").strip()
        if base:
            cand = Path(base) / "gowc-pc" / "game" / "gowc.ini"
            if cand.is_file():
                return cand
    for var in ("LOCALAPPDATA", "APPDATA"):
        base = env_map.get(var, "").strip()
        if base:
            return Path(base) / "gowc-pc" / "game" / "gowc.ini"
    return Path.home() / "AppData" / "Local" / "gowc-pc" / "game" / "gowc.ini"


def _parse_gowc_ini_disc(ini_path: Path) -> str | None:
    if not ini_path.is_file():
        return None
    try:
        text = ini_path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return None
    for raw_line in text.splitlines():
        line = raw_line.strip()
        if not line or line.startswith(";") or line.startswith("#"):
            continue
        if "=" not in line:
            continue
        key, val = line.split("=", 1)
        if key.strip().lower() == "disc":
            val = val.strip()
            if val:
                return _resolve_ini_disc(val, ini_path.parent)
    return None


def _resolve_ini_disc(val: str, ini_dir: Path) -> str:
    if _WIN_DRIVE_PREFIX_RE.match(val) or val.startswith(("/", "\\")) or os.path.isabs(val):
        return val
    return str(ini_dir / val)


def discover_disc(
    *,
    env: Mapping[str, str] | None = None,
    local_config: Path | None = None,
    launcher_ini: Path | None = None,
    dev_ini: Path | None = None,
) -> str:
    env_map = os.environ if env is None else env
    cfg_path = LOCAL_CONFIG_PATH if local_config is None else local_config
    ini_path = _launcher_gowc_ini_path(env_map) if launcher_ini is None else launcher_ini
    if dev_ini is None:
        dev_ini = DEV_GOWC_INI_PATH

    from_env = env_map.get("GOWC_HARNESS_DISC", "").strip()
    if from_env:
        return from_env

    if cfg_path.is_file():
        try:
            data = json.loads(cfg_path.read_text(encoding="utf-8"))
        except (OSError, json.JSONDecodeError) as exc:
            raise RuntimeError(f"Failed to read {cfg_path}: {exc}") from exc
        if isinstance(data, dict):
            disc_val = data.get("disc")
            if isinstance(disc_val, str) and disc_val.strip():
                return disc_val.strip()

    if dev_ini is not None:
        from_dev = _parse_gowc_ini_disc(dev_ini)
        if from_dev:
            return from_dev

    from_ini = _parse_gowc_ini_disc(ini_path)
    if from_ini:
        return from_ini

    ini_hint = f"  3. A disc=... entry in {ini_path}"
    if dev_ini is not None:
        ini_hint = f"  3. A disc=... entry in {dev_ini} (your own build's) or {ini_path}"
    raise RuntimeError(
        "Could not locate a God of War Collection PS3 game copy. Configure one via:\n"
        "  1. Environment variable GOWC_HARNESS_DISC=C:\\path\\to\\BCUS98229\n"
        f"  2. {cfg_path} containing {{\"disc\": \"C:/path/to/BCUS98229\"}}\n"
        f"{ini_hint}"
    )


def to_game_disc_path(raw_path: str) -> str:
    return raw_path.strip()


def to_host_disc_path(raw_path: str) -> Path:
    return Path(raw_path.strip())


DEFAULT_FPS = 30


def compose_game_env(
    *,
    port: int,
    headless: bool = False,
    level: str | None = None,
    paused: bool = False,
    fixed_step: bool = False,
    fps: int | None = DEFAULT_FPS,
    audio: bool = False,
    extra_env: Mapping[str, str] | None = None,
    base_env: Mapping[str, str] | None = None,
) -> dict[str, str]:
    env = dict(os.environ if base_env is None else base_env)

    for k in [k for k in env if k.upper().startswith("GOWC_")]:
        env.pop(k, None)

    env["GOWC_HARNESS"] = str(int(port))
    if paused:
        env["GOWC_HARNESS_PAUSED"] = "1"
    if fixed_step:
        env["GOWC_FIXED_STEP"] = "1"
    if level is not None and str(level).strip():
        env["GOWC_START_LEVEL"] = str(level).strip()
    if headless:
        env["GOWC_HEADLESS"] = "1"
    if fps and int(fps) > 0 and not headless:
        env["GOWC_FPS_LIMIT"] = str(int(fps))
    if not audio:
        env["GOWC_MUTE"] = "1"

    if extra_env:
        for k, v in extra_env.items():
            if v is None:
                env.pop(k, None)
            else:
                env[str(k)] = str(v)

    return env


def _sync_file(src: Path, dst: Path) -> None:
    if dst.exists():
        st_s = src.stat()
        st_d = dst.stat()
        if st_s.st_size == st_d.st_size and st_s.st_mtime_ns == st_d.st_mtime_ns:
            return
    dst.parent.mkdir(parents=True, exist_ok=True)
    tmp = dst.with_name(dst.name + f".tmp.{os.getpid()}")
    try:
        shutil.copy2(src, tmp)
        os.replace(tmp, dst)
    except BaseException:
        try:
            tmp.unlink()
        except OSError:
            pass
        raise


def parse_size(value: Any) -> tuple[int, int]:
    if isinstance(value, str):
        parts = re.split(r"[xX*,]", value.strip())
    elif isinstance(value, (list, tuple)):
        parts = list(value)
    else:
        parts = []
    try:
        if len(parts) != 2:
            raise ValueError
        w, h = (int(str(p).strip()) for p in parts)
    except (TypeError, ValueError):
        raise ValueError(f"size must look like WIDTHxHEIGHT (e.g. 3440x1440), got {value!r}") from None
    if not (64 <= w <= 16384 and 64 <= h <= 16384):
        raise ValueError(f"size {w}x{h} is out of range (each side 64..16384)")
    return w, h


def window_size_for(size: tuple[int, int] | None, visible: bool) -> tuple[int, int] | None:
    if size is not None:
        return size
    return None if visible else DEFAULT_SIZE


def _set_settings_lines(settings_ini: Path, values: Mapping[str, str]) -> None:
    want = {k.lower(): f"{k}={v}" for k, v in values.items()}
    replaced = set(want)
    lines = settings_ini.read_text(encoding="utf-8").splitlines() if settings_ini.exists() else []
    out: list[str] = []
    for line in lines:
        key = line.split("=", 1)[0].strip().lower() if "=" in line else ""
        if key in want:
            out.append(want.pop(key))
        elif key not in replaced:
            out.append(line)
    out.extend(want.values())
    settings_ini.write_bytes(("\r\n".join(out) + "\r\n").encode("utf-8"))


def _set_window_size(settings_ini: Path, size: tuple[int, int]) -> None:
    w, h = size
    _set_settings_lines(settings_ini, {"WindowWidth": str(w), "WindowHeight": str(h)})


_SETTING_KEY_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_]*$")


def check_settings(settings: Mapping[str, Any] | None) -> dict[str, str]:
    out: dict[str, str] = {}
    for key, value in (settings or {}).items():
        k = str(key).strip()
        if not _SETTING_KEY_RE.match(k):
            raise ValueError(f"settings.ini key {key!r} must be a setting name such as RenderHeight")
        if isinstance(value, bool) or not isinstance(value, (str, int)):
            raise ValueError(f"settings.ini {k}= must be a string or an integer")
        v = str(value).strip()
        if not v or "\n" in v or "\r" in v:
            raise ValueError(f"settings.ini {k}= must be one non-empty line")
        out[k] = v
    return out


INI_KEYS = ("language", "enter_button", "userdata")


def check_ini(ini: Mapping[str, Any] | None) -> dict[str, str]:
    out: dict[str, str] = {}
    for key, value in (ini or {}).items():
        k = str(key).strip().lower()
        if k not in INI_KEYS:
            raise ValueError(f"gowc.ini key {key!r} is not allowed (allowed: {', '.join(INI_KEYS)})")
        if isinstance(value, bool) or not isinstance(value, (str, int)):
            raise ValueError(f"gowc.ini {k}= must be a string or an integer")
        v = str(value).strip()
        if "\n" in v or "\r" in v:
            raise ValueError(f"gowc.ini {k}= must be one line")
        if k == "userdata":
            parts = Path(v.replace("\\", "/")).parts
            if not v or os.path.isabs(v) or _WIN_DRIVE_PREFIX_RE.match(v) or v.startswith(("/", "\\")) or ".." in parts:
                raise ValueError("gowc.ini userdata= must be a relative path inside the run directory")
        out[k] = v
    return out


EXE_DIR_VAR = "GOWC_HARNESS_EXE_DIR"


def exe_dir(env: Mapping[str, str] | None = None) -> Path:
    env_map = os.environ if env is None else env
    raw = env_map.get(EXE_DIR_VAR, "").strip()
    return Path(raw) if raw else CMAKE_DIR


def _prepare_run_dir(
    game: str,
    disc_raw: str,
    port: int = DEFAULT_PORT,
    size: tuple[int, int] | None = None,
    ini: Mapping[str, str] | None = None,
    settings: Mapping[str, str] | None = None,
    exes: Path | None = None,
) -> tuple[Path, Path]:
    exe_name = f"{game}.exe"
    src_dir = CMAKE_DIR if exes is None else exes
    built_exe = src_dir / exe_name
    if not built_exe.is_file():
        if src_dir != CMAKE_DIR:
            raise FileNotFoundError(f"{exe_name} not found in {EXE_DIR_VAR}={src_dir}.")
        raise FileNotFoundError(
            f"Built executable not found: {built_exe}. "
            f"Run build(targets=('{game}',)) first."
        )

    rdir = _run_dir(game, port)
    rdir.mkdir(parents=True, exist_ok=True)
    (rdir / "userdata").mkdir(parents=True, exist_ok=True)
    _crash.archive_reports(rdir)

    run_exe = rdir / exe_name
    _sync_file(built_exe, run_exe)

    for dll in src_dir.glob("*.dll"):
        if dll.is_file():
            _sync_file(dll, rdir / dll.name)

    disc_for_game = to_game_disc_path(disc_raw)
    gowc_ini = rdir / "gowc.ini"
    extra_lines = "".join(f"{k}={v}\r\n" for k, v in check_ini(ini).items())
    gowc_ini.write_bytes(f"disc={disc_for_game}\r\nupdates=off\r\n{extra_lines}".encode("utf-8"))

    settings_ini = rdir / "settings.ini"
    if not settings_ini.exists():
        settings_ini.write_bytes(DEFAULT_SETTINGS_INI.encode("utf-8"))
    if size is not None:
        _set_window_size(settings_ini, size)
    if settings:
        _set_settings_lines(settings_ini, check_settings(settings))

    return rdir, run_exe


def _write_state(port: int, state: dict[str, Any]) -> None:
    path = _state_path(port)
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + f".tmp.{os.getpid()}")
    try:
        tmp.write_text(json.dumps(state, indent=2, sort_keys=True) + "\n", encoding="utf-8")
        os.replace(tmp, path)
    except BaseException:
        try:
            tmp.unlink()
        except OSError:
            pass
        raise


def _read_state(port: int) -> dict[str, Any] | None:
    path = _state_path(port)
    if not path.is_file():
        return None
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return None
    return data if isinstance(data, dict) else None


def _remove_state(port: int) -> None:
    try:
        _state_path(port).unlink()
    except FileNotFoundError:
        pass
    except OSError:
        pass


_PROCESS_TERMINATE = 0x0001
_PROCESS_QUERY_LIMITED_INFORMATION = 0x1000
_SYNCHRONIZE = 0x00100000
_STILL_ACTIVE = 259


def _win_kernel32():
    import ctypes

    if not hasattr(ctypes, "WinDLL"):
        raise RuntimeError(
            f"This Python (sys.platform={sys.platform!r}) has no Windows API: run the harness with a native Windows "
            "Python (python.org, or MSYS2 CLANG64's mingw-w64-clang-x86_64-python), not MSYS's /usr/bin/python."
        )
    from ctypes import wintypes

    kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
    kernel32.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
    kernel32.OpenProcess.restype = wintypes.HANDLE
    kernel32.GetExitCodeProcess.argtypes = [wintypes.HANDLE, ctypes.POINTER(wintypes.DWORD)]
    kernel32.GetExitCodeProcess.restype = wintypes.BOOL
    kernel32.GetProcessTimes.argtypes = [
        wintypes.HANDLE,
        ctypes.POINTER(wintypes.FILETIME),
        ctypes.POINTER(wintypes.FILETIME),
        ctypes.POINTER(wintypes.FILETIME),
        ctypes.POINTER(wintypes.FILETIME),
    ]
    kernel32.GetProcessTimes.restype = wintypes.BOOL
    kernel32.TerminateProcess.argtypes = [wintypes.HANDLE, wintypes.UINT]
    kernel32.TerminateProcess.restype = wintypes.BOOL
    kernel32.WaitForSingleObject.argtypes = [wintypes.HANDLE, wintypes.DWORD]
    kernel32.WaitForSingleObject.restype = wintypes.DWORD
    kernel32.CloseHandle.argtypes = [wintypes.HANDLE]
    kernel32.CloseHandle.restype = wintypes.BOOL
    return kernel32


def _win_live_creation_time(kernel32: Any, handle: Any) -> int | None:
    import ctypes
    from ctypes import wintypes

    code = wintypes.DWORD(0)
    if not kernel32.GetExitCodeProcess(handle, ctypes.byref(code)) or code.value != _STILL_ACTIVE:
        return None
    creation = wintypes.FILETIME()
    exit_t = wintypes.FILETIME()
    kernel_t = wintypes.FILETIME()
    user_t = wintypes.FILETIME()
    if not kernel32.GetProcessTimes(
        handle,
        ctypes.byref(creation),
        ctypes.byref(exit_t),
        ctypes.byref(kernel_t),
        ctypes.byref(user_t),
    ):
        return None
    return (int(creation.dwHighDateTime) << 32) | int(creation.dwLowDateTime)


def _win_terminate_verified(pid: int, expected_starttime: int, timeout: float = 5.0) -> bool:
    kernel32 = _win_kernel32()
    handle = kernel32.OpenProcess(
        _PROCESS_TERMINATE | _PROCESS_QUERY_LIMITED_INFORMATION | _SYNCHRONIZE, False, int(pid)
    )
    if not handle:
        return False
    try:
        if _win_live_creation_time(kernel32, handle) != expected_starttime:
            return False
        if not kernel32.TerminateProcess(handle, 1):
            return False
        kernel32.WaitForSingleObject(handle, max(0, int(timeout * 1000)))
        return True
    finally:
        kernel32.CloseHandle(handle)


def _get_proc_starttime(pid: int) -> int | None:
    if not isinstance(pid, int) or isinstance(pid, bool) or pid <= 0:
        return None

    kernel32 = _win_kernel32()
    handle = kernel32.OpenProcess(_PROCESS_QUERY_LIMITED_INFORMATION, False, pid)
    if not handle:
        return None
    try:
        return _win_live_creation_time(kernel32, handle)
    finally:
        kernel32.CloseHandle(handle)


def _is_pid_alive(pid: int) -> bool:
    if not isinstance(pid, int) or isinstance(pid, bool) or pid <= 0:
        return False

    proc = _SPAWNED_PROCS.get(pid)
    if proc is not None:
        if proc.poll() is not None:
            _SPAWNED_PROCS.pop(pid, None)
            return False
        return True

    import ctypes
    from ctypes import wintypes

    kernel32 = _win_kernel32()
    handle = kernel32.OpenProcess(_PROCESS_QUERY_LIMITED_INFORMATION, False, pid)
    if not handle:
        return False
    try:
        code = wintypes.DWORD(0)
        if not kernel32.GetExitCodeProcess(handle, ctypes.byref(code)):
            return False
        return code.value == _STILL_ACTIVE
    finally:
        kernel32.CloseHandle(handle)


def _is_state_alive(state: Mapping[str, Any] | None) -> bool:
    if not isinstance(state, Mapping):
        return False
    pid = state.get("pid")
    if not isinstance(pid, int) or isinstance(pid, bool) or pid <= 0:
        return False
    expected_st = state.get("proc_starttime")
    if not isinstance(expected_st, int) or isinstance(expected_st, bool):
        return False
    if not _is_pid_alive(pid):
        return False
    actual_st = _get_proc_starttime(pid)
    if actual_st is None or actual_st != expected_st:
        return False
    return True


def _is_port_listening(port: int, timeout: float = 0.2) -> bool:
    try:
        with socket.create_connection(("127.0.0.1", int(port)), timeout=timeout):
            return True
    except OSError:
        return False


@contextlib.contextmanager
def _port_lock(port: int):
    port_i = int(port)
    with _PORT_LOCKS_GUARD:
        tlock = _PORT_LOCKS.get(port_i)
        if tlock is None:
            tlock = threading.Lock()
            _PORT_LOCKS[port_i] = tlock

    with tlock:
        BUILD_ROOT.mkdir(parents=True, exist_ok=True)
        lock_path = BUILD_ROOT / f"launch-{port_i}.lock"
        fp = open(lock_path, "a+b")
        try:
            import errno
            import msvcrt

            fp.seek(0, os.SEEK_END)
            if fp.tell() == 0:
                fp.write(b"\x00")
                fp.flush()
            deadline = time.monotonic() + 60.0
            while True:
                fp.seek(0)
                try:
                    msvcrt.locking(fp.fileno(), msvcrt.LK_NBLCK, 1)
                    break
                except OSError as exc:
                    if exc.errno not in (errno.EACCES, errno.EDEADLK) or time.monotonic() >= deadline:
                        raise
                    time.sleep(0.05)
            try:
                yield
            finally:
                try:
                    fp.seek(0)
                    msvcrt.locking(fp.fileno(), msvcrt.LK_UNLCK, 1)
                except OSError:
                    pass
        finally:
            fp.close()


def _tcp_json_request(port: int, payload: dict[str, Any], timeout: float = 1.0) -> dict[str, Any] | None:
    data = (json.dumps(payload, separators=(",", ":")) + "\n").encode("utf-8")
    try:
        with socket.create_connection(("127.0.0.1", int(port)), timeout=timeout) as sock:
            sock.settimeout(timeout)
            sock.sendall(data)
            buf = bytearray()
            while len(buf) < 65536:
                chunk = sock.recv(4096)
                if not chunk:
                    break
                buf.extend(chunk)
                nl = buf.find(b"\n")
                if nl != -1:
                    line = bytes(buf[:nl]).decode("utf-8", errors="replace").strip()
                    if not line:
                        return None
                    parsed = json.loads(line)
                    return parsed if isinstance(parsed, dict) else None
            if buf:
                parsed = json.loads(buf.decode("utf-8", errors="replace").strip())
                return parsed if isinstance(parsed, dict) else None
    except (OSError, json.JSONDecodeError, ValueError):
        return None
    return None


def _ping_harness(port: int, timeout: float = 1.0) -> bool:
    resp = _tcp_json_request(port, {"id": 1, "cmd": "ping"}, timeout=timeout)
    return bool(resp and resp.get("ok") is True and resp.get("pong") is True)


def _send_tcp_quit(port: int, timeout: float = 1.0) -> bool:
    data = b'{"cmd":"quit"}\n'
    try:
        with socket.create_connection(("127.0.0.1", int(port)), timeout=timeout) as sock:
            sock.settimeout(timeout)
            sock.sendall(data)
            try:
                sock.recv(1024)
            except OSError:
                pass
            return True
    except OSError:
        return False


def _read_log_tail(log_path: Path, max_lines: int = 40, max_bytes: int = 8192) -> str:
    if not log_path.is_file():
        return "(no log output)"
    try:
        raw = log_path.read_bytes()
    except OSError:
        return "(unable to read log)"
    if len(raw) > max_bytes:
        raw = raw[-max_bytes:]
    lines = raw.decode("utf-8", errors="replace").splitlines()
    return "\n".join(lines[-max_lines:]) if lines else "(empty log)"


def _wait_for_harness(
    proc: subprocess.Popen[Any],
    *,
    game: str,
    port: int,
    log_path: Path,
    run_dir: Path,
    timeout: float,
    poll_interval: float = 0.2,
) -> None:
    deadline = time.monotonic() + float(timeout)
    while True:
        rc = proc.poll()
        if rc is not None:
            _SPAWNED_PROCS.pop(proc.pid, None)
            _remove_state(port)
            tail = _read_log_tail(log_path)
            game_log = run_dir / f"{game}.log"
            extra = ""
            if game_log.is_file():
                extra = f"\n--- {game_log.name} tail ---\n{_read_log_tail(game_log, max_lines=25)}"
            raise RuntimeError(
                f"{game} exited with code {rc} before harness answered on 127.0.0.1:{port}.\n"
                f"--- {log_path} tail ---\n{tail}{extra}"
            )

        remaining = deadline - time.monotonic()
        if remaining <= 0:
            raise TimeoutError(
                f"Timed out after {timeout:.1f}s waiting for {game} harness on 127.0.0.1:{port}. "
                f"Log: {log_path}"
            )

        if _ping_harness(port, timeout=min(1.0, remaining)):
            return

        remaining = deadline - time.monotonic()
        if remaining <= 0:
            continue
        time.sleep(min(poll_interval, remaining))


WINDOWS_TOOLCHAIN_VAR = "GOWC_HARNESS_TOOLCHAIN"
_WINDOWS_TOOL_PACKAGES = {
    "clang++": "mingw-w64-clang-x86_64-clang",
    "cmake": "mingw-w64-clang-x86_64-cmake",
    "ninja": "mingw-w64-clang-x86_64-ninja",
    "zlib": "mingw-w64-clang-x86_64-zlib",
}
_MSYS2_INSTALL_HINT = (
    "Install MSYS2 (https://www.msys2.org/) and, in its CLANG64 shell, run: pacman -S "
    + " ".join(_WINDOWS_TOOL_PACKAGES.values())
    + f". If MSYS2 lives somewhere else, set {WINDOWS_TOOLCHAIN_VAR} to the folder holding clang++.exe "
    "(e.g. C:\\msys64\\clang64\\bin)."
)


def _msys2_roots(env: Mapping[str, str]) -> list[str]:
    roots = ["C:\\msys64"]
    drive = env.get("SystemDrive", env.get("SYSTEMDRIVE", "")).strip()
    if drive and drive.upper() != "C:":
        roots.append(drive + "\\msys64")
    roots.append("C:\\tools\\msys64")
    profile = env.get("USERPROFILE", "").strip()
    if profile:
        roots.append(os.path.join(profile, "scoop", "apps", "msys2", "current"))
    return roots


def _exe_in(folder: str, name: str) -> str | None:
    for cand in (name + ".exe", name):
        path = os.path.join(folder, cand)
        if os.path.isfile(path):
            return path
    return None


def _clang_target(clang: str) -> str | None:
    try:
        res = subprocess.run(
            [clang, "-dumpmachine"],
            stdin=subprocess.DEVNULL,
            stdout=subprocess.PIPE,
            stderr=subprocess.DEVNULL,
            timeout=30,
            check=False,
        )
    except (OSError, subprocess.SubprocessError):
        return None
    if res.returncode != 0:
        return None
    return res.stdout.decode("utf-8", errors="replace").strip() or None


def _is_mingw_target(target: str | None) -> bool:
    low = (target or "").lower()
    return "windows-gnu" in low or "mingw" in low


def _find_zlib(bin_dir: str) -> str | None:
    prefix = os.path.dirname(os.path.normpath(bin_dir))
    for rel in (("lib",), ("x86_64-w64-mingw32", "lib")):
        for name in ("libz.a", "libz.dll.a"):
            path = os.path.join(prefix, *rel, name)
            if os.path.isfile(path):
                return path
    return None


def find_windows_toolchain(env: Mapping[str, str] | None = None) -> dict[str, Any]:
    env_map = os.environ if env is None else env
    path_var = env_map.get("PATH", env_map.get("Path", ""))
    searched: list[str] = []
    notes: list[str] = []

    def _which(name: str) -> str | None:
        return shutil.which(name, path=path_var) if path_var else None

    def _found(source: str, bin_dir: str, clang: str, target: str | None) -> dict[str, Any]:
        tools: dict[str, str | None] = {
            "clang++": clang,
            "cmake": _exe_in(bin_dir, "cmake") or _which("cmake"),
            "ninja": _exe_in(bin_dir, "ninja") or _which("ninja"),
            "windres": _exe_in(bin_dir, "windres") or _exe_in(bin_dir, "llvm-windres"),
            "zlib": _find_zlib(bin_dir),
        }
        missing = [name for name in _WINDOWS_TOOL_PACKAGES if not tools.get(name)]
        error = None
        if target is None:
            notes.append(f"{clang} -dumpmachine did not answer; assuming it builds for MinGW")
        elif not _is_mingw_target(target):
            error = (
                f"{clang} builds for {target}, not MinGW (x86_64-w64-windows-gnu): use MSYS2 CLANG64's clang++. "
                + _MSYS2_INSTALL_HINT
            )
        if missing and error is None:
            pkgs = " ".join(_WINDOWS_TOOL_PACKAGES[m] for m in missing)
            error = (
                f"Found clang++ in {bin_dir}, but not {', '.join(missing)}. "
                f"In the MSYS2 CLANG64 shell, run: pacman -S {pkgs}"
            )
        return {
            "ok": error is None,
            "source": source,
            "bin_dir": bin_dir,
            "tools": tools,
            "target": target,
            "missing": missing,
            "searched": searched,
            "notes": notes,
            "error": error,
        }

    override = env_map.get(WINDOWS_TOOLCHAIN_VAR, "").strip()
    if override:
        base = os.path.expanduser(override)
        for cand in (base, os.path.join(base, "bin"), os.path.join(base, "clang64", "bin")):
            searched.append(cand)
            clang = _exe_in(cand, "clang++")
            if clang:
                return _found(WINDOWS_TOOLCHAIN_VAR, cand, clang, _clang_target(clang))
        return {
            "ok": False,
            "source": None,
            "bin_dir": None,
            "tools": {name: None for name in (*_WINDOWS_TOOL_PACKAGES, "windres")},
            "target": None,
            "missing": list(_WINDOWS_TOOL_PACKAGES),
            "searched": searched,
            "notes": notes,
            "error": f"{WINDOWS_TOOLCHAIN_VAR}={override} has no clang++.exe (looked in {', '.join(searched)}). "
            + _MSYS2_INSTALL_HINT,
        }

    on_path = _which("clang++")
    if on_path:
        searched.append(os.path.dirname(on_path))
        target = _clang_target(on_path)
        if target is None or _is_mingw_target(target):
            return _found("PATH", os.path.dirname(on_path), on_path, target)
        notes.append(f"skipped {on_path} on PATH: it builds for {target}, not MinGW")

    for root in _msys2_roots(env_map):
        cand = os.path.join(root, "clang64", "bin")
        searched.append(cand)
        clang = _exe_in(cand, "clang++")
        if clang:
            return _found("msys2", cand, clang, _clang_target(clang))

    return {
        "ok": False,
        "source": None,
        "bin_dir": None,
        "tools": {name: None for name in (*_WINDOWS_TOOL_PACKAGES, "windres")},
        "target": None,
        "missing": list(_WINDOWS_TOOL_PACKAGES),
        "searched": searched,
        "notes": notes,
        "error": "No MSYS2 CLANG64 clang++ found (looked on PATH and in " + ", ".join(searched) + "). "
        + _MSYS2_INSTALL_HINT,
    }


def _cmake_path(path: str) -> str:
    return path.replace("\\", "/")


def _cmake_cache_value(cache: Path, key: str) -> str | None:
    try:
        text = cache.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return None
    for line in text.splitlines():
        if line.startswith(key + ":"):
            return line.split("=", 1)[1].strip() if "=" in line else None
    return None


def _same_dir(a: str, b: str) -> bool:
    return os.path.normcase(os.path.normpath(a.replace("/", os.sep))) == os.path.normcase(
        os.path.normpath(b.replace("/", os.sep))
    )


def windows_build_commands(
    toolchain: Mapping[str, Any],
    targets: Iterable[str],
    jobs: int | None = None,
    verbose: bool = False,
    build_type: str = "RelWithDebInfo",
) -> tuple[list[str] | None, list[str], dict[str, str]]:
    tools = toolchain["tools"]
    cmake = str(tools["cmake"])
    env = dict(os.environ)
    path_key = next((k for k in env if k.upper() == "PATH"), "PATH")
    bin_dir = str(toolchain["bin_dir"])
    env[path_key] = bin_dir + os.pathsep + env.get(path_key, "") if env.get(path_key) else bin_dir

    configure: list[str] | None = None
    if not (CMAKE_DIR / "build.ninja").is_file():
        configure = [
            cmake,
            "-S",
            str(REPO_ROOT),
            "-B",
            str(CMAKE_DIR),
            "-G",
            "Ninja",
            f"-DCMAKE_CXX_COMPILER={_cmake_path(str(tools['clang++']))}",
            f"-DCMAKE_MAKE_PROGRAM={_cmake_path(str(tools['ninja']))}",
            f"-DCMAKE_BUILD_TYPE={build_type}",
        ]
        if tools.get("windres"):
            configure.append(f"-DCMAKE_RC_COMPILER={_cmake_path(str(tools['windres']))}")

    build_cmd = [cmake, "--build", str(CMAKE_DIR), "--target", *targets]
    if jobs is not None:
        build_cmd.extend(["-j", str(int(jobs))])
    if verbose:
        build_cmd.append("--verbose")
    return configure, build_cmd, env


def _windows_build(target_list: list[str], jobs: int | None, verbose: bool, out_target: Any) -> int:
    toolchain = find_windows_toolchain()
    if not toolchain["ok"]:
        print(f"[gowc-harness] cannot build: {toolchain['error']}", file=sys.stderr)
        return 2
    home = _cmake_cache_value(CMAKE_DIR / "CMakeCache.txt", "CMAKE_HOME_DIRECTORY")
    if home is not None and not _same_dir(home, str(REPO_ROOT)):
        print(
            f"[gowc-harness] cannot build: {CMAKE_DIR} was configured for the source folder {home} "
            f"(not {REPO_ROOT}). Delete {CMAKE_DIR} and build again.",
            file=sys.stderr,
        )
        return 2
    CMAKE_DIR.mkdir(parents=True, exist_ok=True)
    configure, build_cmd, env = windows_build_commands(toolchain, target_list, jobs=jobs, verbose=verbose)
    print(f"[gowc-harness] Windows build with {toolchain['bin_dir']} ({toolchain['source']})", file=sys.stderr)
    try:
        if configure is not None:
            cfg = subprocess.run(configure, cwd=str(REPO_ROOT), env=env, stdout=out_target, check=False)
            if cfg.returncode != 0:
                return int(cfg.returncode)
        res = subprocess.run(build_cmd, cwd=str(REPO_ROOT), env=env, stdout=out_target, check=False)
    except OSError as exc:
        print(f"[gowc-harness] cannot run {build_cmd[0]}: {exc}", file=sys.stderr)
        return 2
    return int(res.returncode)


_CREATE_NEW_PROCESS_GROUP = 0x00000200
_CREATE_NO_WINDOW = 0x08000000


def windows_creationflags() -> int:
    return int(getattr(subprocess, "CREATE_NEW_PROCESS_GROUP", _CREATE_NEW_PROCESS_GROUP)) | int(
        getattr(subprocess, "CREATE_NO_WINDOW", _CREATE_NO_WINDOW)
    )


def _build_windows_launch_cmd(
    *,
    run_exe: Path,
    headless: bool,
    visible: bool,
    game_env: Mapping[str, str],
) -> tuple[list[str], dict[str, str], dict[str, Any]]:
    env = dict(game_env)
    meta: dict[str, Any] = {}
    if headless:
        meta["display"] = "none"
    elif visible:
        meta["display"] = "visible"
    else:
        env.setdefault("GOWC_OFFSCREEN", "1")
        meta["display"] = "offscreen-window" if env["GOWC_OFFSCREEN"].strip() not in ("", "0") else "visible"
    return [str(run_exe)], env, meta


def _build_stdout_target() -> Any:
    try:
        sys.stderr.fileno()
        return sys.stderr
    except (AttributeError, OSError, ValueError):
        return 2


def build(
    targets: Iterable[str] | str = ("gow1",),
    jobs: int | None = None,
    verbose: bool = False,
) -> int:
    target_list = [targets] if isinstance(targets, str) else list(targets)
    if not target_list:
        target_list = ["gow1"]
    return _windows_build(target_list, jobs, verbose, _build_stdout_target())


def _crash_of(state: Mapping[str, Any]) -> Path | None:
    run_dir = state.get("run_dir")
    started = state.get("started")
    if not isinstance(run_dir, str) or not isinstance(started, (int, float)):
        return None
    return _crash.current_report(run_dir, started)


def running(port: int = DEFAULT_PORT) -> dict[str, Any] | None:
    state = _read_state(port)
    if state is None:
        return None
    if state.get("crashed") and not _is_state_alive(state):
        report = _crash_of(state)
        if report is None:
            _remove_state(port)
            return None
        return {**state, "alive": False, "responding": False, **_crash.brief(report)}
    if not _is_state_alive(state):
        report = _crash_of(state)
        if report is None:
            _remove_state(port)
            return None
        crashed = {**state, "crashed": True, "crash_report": str(report)}
        _write_state(port, crashed)
        return {**crashed, "alive": False, "responding": False, **_crash.brief(report)}
    result = dict(state)
    result["alive"] = True
    result["responding"] = _ping_harness(int(port), timeout=0.5)
    if not result["responding"]:
        report = _crash_of(state)
        if report is not None:
            result.update({"crashed": True, **_crash.brief(report)})
    return result


def launch(
    game: str = "gow1",
    port: int = DEFAULT_PORT,
    env: Mapping[str, str] | None = None,
    headless: bool = False,
    visible: bool = False,
    level: str | None = None,
    paused: bool = False,
    fixed_step: bool = False,
    wait: bool = True,
    timeout: float = 180.0,
    fps: int | None = DEFAULT_FPS,
    audio: bool = False,
    size: tuple[int, int] | str | None = None,
    ini: Mapping[str, Any] | None = None,
    settings: Mapping[str, Any] | None = None,
) -> dict[str, Any]:
    port = int(port)
    size = parse_size(size) if size is not None else None
    ini_lines = check_ini(ini)
    settings_lines = check_settings(settings)

    runner_env = dict(os.environ)
    if env:
        for k, v in env.items():
            if v is None:
                runner_env.pop(k, None)
            else:
                runner_env[str(k)] = str(v)

    with _port_lock(port):
        existing = running(port)
        if existing is not None and existing.get("alive", True):
            raise RuntimeError(
                f"An instance is already running on port {port} "
                f"(pid={existing.get('pid')}, game={existing.get('game')}). "
                f"Call stop(port={port}) first."
            )

        if _is_port_listening(port, timeout=0.2):
            raise RuntimeError(
                f"Port {port} on 127.0.0.1 is already in use by an untracked process. "
                f"Stop that process or choose a different port."
            )

        disc_raw = discover_disc(env=runner_env)
        disc_host = to_host_disc_path(disc_raw)
        if not disc_host.exists():
            raise RuntimeError(f"Configured game copy path does not exist: {disc_host}")

        window_size = window_size_for(size, visible)
        run_dir, run_exe = _prepare_run_dir(
            game,
            disc_raw,
            port=port,
            size=window_size,
            ini=ini_lines,
            settings=settings_lines,
            exes=exe_dir(runner_env),
        )

        game_env = compose_game_env(
            port=port,
            headless=headless,
            level=level,
            paused=paused,
            fixed_step=fixed_step,
            fps=fps,
            audio=audio,
            extra_env=env,
        )

        cmd, launch_env, extra_meta = _build_windows_launch_cmd(
            run_exe=run_exe, headless=headless, visible=visible, game_env=game_env
        )

        LOGS_DIR.mkdir(parents=True, exist_ok=True)
        log_path = _log_path(game, port)
        log_fp = open(log_path, "wb")
        try:
            popen_kwargs: dict[str, Any] = {
                "cwd": str(run_dir),
                "env": launch_env,
                "stdin": subprocess.DEVNULL,
                "stdout": log_fp,
                "stderr": subprocess.STDOUT,
                "close_fds": True,
                "creationflags": windows_creationflags(),
            }

            proc = subprocess.Popen(cmd, **popen_kwargs)
        finally:
            log_fp.close()

        _SPAWNED_PROCS[proc.pid] = proc
        proc_starttime = _get_proc_starttime(proc.pid)

        state: dict[str, Any] = {
            "pid": proc.pid,
            "port": port,
            "game": game,
            "run_dir": str(run_dir),
            "log": str(log_path),
            "started": time.time(),
            "display": extra_meta.get("display", "visible"),
        }
        if proc_starttime is not None:
            state["proc_starttime"] = proc_starttime
        if "warning" in extra_meta:
            state["warning"] = extra_meta["warning"]

        _write_state(port, state)

    if wait:
        _wait_for_harness(
            proc,
            game=game,
            port=port,
            log_path=log_path,
            run_dir=run_dir,
            timeout=timeout,
        )

    result: dict[str, Any] = {
        "pid": proc.pid,
        "port": port,
        "run_dir": str(run_dir),
        "log": str(log_path),
        "game": game,
        "display": state["display"],
    }
    if size is not None:
        result["size"] = f"{size[0]}x{size[1]}"
    if ini_lines:
        result["ini"] = dict(ini_lines)
    if settings_lines:
        result["settings"] = dict(settings_lines)
    if "warning" in state:
        result["warning"] = state["warning"]
    return result


def _wait_pid_exit(pid: int, timeout: float, *, expected_starttime: int | None = None) -> bool:
    def _exited() -> bool:
        if not _is_pid_alive(pid):
            return True
        if expected_starttime is not None:
            cur_st = _get_proc_starttime(pid)
            if cur_st is None or cur_st != expected_starttime:
                return True
        return False

    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if _exited():
            return True
        time.sleep(0.1)
    return _exited()


def _stop_unlocked(port: int, *, force: bool) -> bool:
    state = _read_state(port)
    if state is None:
        return False

    if not _is_state_alive(state):
        _remove_state(port)
        return False

    pid = state["pid"]
    expected_st = state["proc_starttime"]

    if not force and _send_tcp_quit(port, timeout=1.0):
        if _wait_pid_exit(pid, 5.0, expected_starttime=expected_st):
            _SPAWNED_PROCS.pop(pid, None)
            _remove_state(port)
            return True

    _win_terminate_verified(pid, expected_st, timeout=5.0)
    _wait_pid_exit(pid, 2.0, expected_starttime=expected_st)

    _SPAWNED_PROCS.pop(pid, None)
    _remove_state(port)
    return True


def stop(port: int = DEFAULT_PORT, force: bool = False) -> bool:
    port = int(port)
    with _port_lock(port):
        return _stop_unlocked(port, force=force)


def _parse_env_pairs(pairs: list[str] | None) -> dict[str, str]:
    out: dict[str, str] = {}
    for item in pairs or []:
        if "=" not in item:
            raise argparse.ArgumentTypeError(f"Expected KEY=VALUE, got: {item!r}")
        k, v = item.split("=", 1)
        out[k] = v
    return out


def _cli_main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="gowc-pc agent harness runner")
    sub = parser.add_subparsers(dest="command", required=True)

    p_build = sub.add_parser("build", help="Build game target(s)")
    p_build.add_argument("targets", nargs="*", default=["gow1"], help="CMake targets (default: gow1)")
    p_build.add_argument("-j", "--jobs", type=int, default=None, help="Parallel build jobs")
    p_build.add_argument("-v", "--verbose", action="store_true", help="Verbose build output")

    p_launch = sub.add_parser("launch", help="Launch a game instance")
    p_launch.add_argument("--game", default="gow1", help="Game exe stem (default: gow1)")
    p_launch.add_argument("--port", type=int, default=DEFAULT_PORT, help=f"Harness TCP port (default: {DEFAULT_PORT})")
    p_launch.add_argument("--headless", action="store_true", help="Run with GOWC_HEADLESS=1 (no renderer)")
    p_launch.add_argument("--visible", action="store_true", help="Open a visible window on desktop")
    p_launch.add_argument("--level", default=None, help="Set GOWC_START_LEVEL")
    p_launch.add_argument("--paused", action="store_true", help="Set GOWC_HARNESS_PAUSED=1")
    p_launch.add_argument("--fixed-step", action="store_true", help="Set GOWC_FIXED_STEP=1")
    p_launch.add_argument(
        "--fps", type=int, default=DEFAULT_FPS, help=f"Frame rate limit (default {DEFAULT_FPS}; 0: the game's 60)"
    )
    p_launch.add_argument("--audio", action="store_true", help="Play sound (default: muted, GOWC_MUTE=1)")
    p_launch.add_argument("--size", default=None, metavar="WxH", help="Off-screen output and window size (default 1280x720)")
    p_launch.add_argument(
        "--ini", action="append", default=[], metavar="KEY=VAL", help="Extra gowc.ini line (language, enter_button, userdata)"
    )
    p_launch.add_argument(
        "--setting", action="append", default=[], metavar="KEY=VAL", help="settings.ini line written before launch"
    )
    p_launch.add_argument("--no-wait", action="store_true", help="Do not wait for harness TCP ping")
    p_launch.add_argument("--timeout", type=float, default=180.0, help="Wait timeout in seconds")
    p_launch.add_argument("--env", action="append", default=[], metavar="KEY=VAL", help="Extra environment variable")

    p_stop = sub.add_parser("stop", help="Stop a running game instance")
    p_stop.add_argument("--port", type=int, default=DEFAULT_PORT, help=f"Harness TCP port (default: {DEFAULT_PORT})")
    p_stop.add_argument("--force", action="store_true", help="Force kill immediately without TCP quit")

    p_run = sub.add_parser("running", help="Check whether an instance is running")
    p_run.add_argument("--port", type=int, default=DEFAULT_PORT, help=f"Harness TCP port (default: {DEFAULT_PORT})")

    args = parser.parse_args(argv)

    if args.command == "build":
        rc = build(targets=tuple(args.targets), jobs=args.jobs, verbose=args.verbose)
        print(json.dumps({"rc": rc, "ok": rc == 0, "targets": args.targets}))
        return rc

    if args.command == "launch":
        extra_env = _parse_env_pairs(args.env)
        info = launch(
            game=args.game,
            port=args.port,
            env=extra_env or None,
            headless=args.headless,
            visible=args.visible,
            level=args.level,
            paused=args.paused,
            fixed_step=args.fixed_step,
            wait=not args.no_wait,
            timeout=args.timeout,
            fps=args.fps,
            audio=args.audio,
            size=args.size,
            ini=_parse_env_pairs(args.ini) or None,
            settings=_parse_env_pairs(args.setting) or None,
        )
        print(json.dumps(info))
        return 0

    if args.command == "stop":
        stopped = stop(port=args.port, force=args.force)
        print(json.dumps({"stopped": stopped, "port": args.port}))
        return 0

    if args.command == "running":
        info = running(port=args.port)
        print(json.dumps(info))
        return 0

    return 2


if __name__ == "__main__":
    raise SystemExit(_cli_main())
