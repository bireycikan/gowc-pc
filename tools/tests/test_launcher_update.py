from __future__ import annotations

import hashlib
import io
import json
import os
import shutil
import subprocess
import threading
import unittest
import zipfile
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DEFAULT_EXE = ROOT / "build" / "harness" / "launcher-target" / "release" / "gowc-launcher.exe"
LAUNCHER_EXE = Path(os.environ.get("GOWC_TEST_LAUNCHER_EXE") or DEFAULT_EXE)
WORK = ROOT / "build" / "harness" / "launcher-update"
NEW_VERSION = "99.0.0"


def package(files: dict[str, bytes]) -> bytes:
    out = io.BytesIO()
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        for name, data in files.items():
            z.writestr(name, data)
    return out.getvalue()


class FakeGitHub:
    def __init__(self, tag: str, zip_bytes: bytes, digest: str | None = None) -> None:
        self.zip_bytes = zip_bytes
        self.requests: list[str] = []
        digest = digest or "sha256:" + hashlib.sha256(zip_bytes).hexdigest()
        owner = self

        class Handler(BaseHTTPRequestHandler):
            def do_GET(self) -> None:
                owner.requests.append(self.path)
                if self.path == "/latest":
                    body = json.dumps(owner.release).encode()
                elif self.path == "/package.zip":
                    body = owner.zip_bytes
                else:
                    self.send_error(404)
                    return
                self.send_response(200)
                self.send_header("Content-Length", str(len(body)))
                self.end_headers()
                self.wfile.write(body)

            def log_message(self, *args: object) -> None:
                pass

        self.server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        base = f"http://127.0.0.1:{self.server.server_address[1]}"
        version = tag.lstrip("v")
        self.release = {
            "tag_name": tag,
            "html_url": f"{base}/release",
            "body": "notes",
            "assets": [{
                "name": f"gowc-pc-{version}-windows-x64.zip",
                "browser_download_url": f"{base}/package.zip",
                "digest": digest,
            }],
        }
        self.url = f"{base}/latest"
        threading.Thread(target=self.server.serve_forever, daemon=True).start()

    def close(self) -> None:
        self.server.shutdown()
        self.server.server_close()


@unittest.skipUnless(LAUNCHER_EXE.is_file(), f"no launcher at {LAUNCHER_EXE}; build it with cargo build --release "
                     "--target-dir build/harness/launcher-target in launcher/, or set GOWC_TEST_LAUNCHER_EXE")
class LauncherUpdate(unittest.TestCase):
    def setUp(self) -> None:
        self.folder = WORK / f"run-{os.getpid()}-{self._testMethodName}"
        shutil.rmtree(self.folder, ignore_errors=True)
        (self.folder / "userdata").mkdir(parents=True)
        shutil.copy2(LAUNCHER_EXE, self.folder / "gowc-launcher.exe")
        self.player = {
            "gamesel.exe": b"old game",
            "gowc.ini": b"disc=D:\\PS3\\gowc.iso\r\nupdates=on\r\n",
            "settings.ini": b"VSync=0\r\n",
            "userdata/save.dat": b"save",
        }
        for name, data in self.player.items():
            (self.folder / name).write_bytes(data)
        self.servers: list[FakeGitHub] = []

    def tearDown(self) -> None:
        for server in self.servers:
            server.close()
        shutil.rmtree(self.folder, ignore_errors=True)

    def serve(self, tag: str, zip_bytes: bytes, digest: str | None = None) -> FakeGitHub:
        server = FakeGitHub(tag, zip_bytes, digest)
        self.servers.append(server)
        return server

    def run_update(self, url: str) -> subprocess.CompletedProcess[str]:
        env = {k: v for k, v in os.environ.items() if not k.startswith("GOWC_")}
        env["GOWC_UPDATE_URL"] = url
        return subprocess.run([str(self.folder / "gowc-launcher.exe"), "--update"], cwd=self.folder, env=env,
                              capture_output=True, text=True, timeout=60)

    def assert_player_files_kept(self) -> None:
        for name, data in self.player.items():
            if name != "gamesel.exe":
                self.assertEqual((self.folder / name).read_bytes(), data, name)

    def test_installs_a_newer_release_and_keeps_the_player_files(self) -> None:
        new = {"gowc-launcher.exe": b"new launcher", "gamesel.exe": b"new game", "LICENSE": b"MIT"}
        server = self.serve(f"v{NEW_VERSION}", package(new))
        result = self.run_update(server.url)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn(f"installed v{NEW_VERSION}", result.stdout)
        self.assertEqual(server.requests, ["/latest", "/package.zip"])
        for name, data in new.items():
            self.assertEqual((self.folder / name).read_bytes(), data, name)
        self.assertTrue((self.folder / "gowc-launcher.exe.update-old").is_file())
        self.assertFalse((self.folder / "update").exists())
        self.assert_player_files_kept()

    def test_a_package_that_does_not_match_its_digest_changes_nothing(self) -> None:
        zip_bytes = package({"gowc-launcher.exe": b"new launcher", "gamesel.exe": b"new game"})
        server = self.serve(f"v{NEW_VERSION}", zip_bytes, "sha256:" + "0" * 64)
        result = self.run_update(server.url)
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertIn("does not match", result.stdout)
        self.assertEqual((self.folder / "gowc-launcher.exe").read_bytes(), LAUNCHER_EXE.read_bytes())
        self.assertEqual((self.folder / "gamesel.exe").read_bytes(), b"old game")
        self.assertEqual(sorted(p.name for p in self.folder.iterdir()),
                         ["gamesel.exe", "gowc-launcher.exe", "gowc.ini", "settings.ini", "userdata"])
        self.assert_player_files_kept()

    def test_a_package_that_would_replace_the_settings_changes_nothing(self) -> None:
        zip_bytes = package({"gowc-launcher.exe": b"l", "gamesel.exe": b"g", "gowc.ini": b"disc="})
        server = self.serve(f"v{NEW_VERSION}", zip_bytes)
        result = self.run_update(server.url)
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertEqual((self.folder / "gamesel.exe").read_bytes(), b"old game")
        self.assertFalse((self.folder / "update").exists())
        self.assert_player_files_kept()

    def test_the_same_or_an_older_release_is_up_to_date(self) -> None:
        server = self.serve("v0.0.1", package({"gowc-launcher.exe": b"l", "gamesel.exe": b"g"}))
        result = self.run_update(server.url)
        self.assertEqual(result.returncode, 0, result.stdout)
        self.assertIn("up to date", result.stdout)
        self.assertEqual(server.requests, ["/latest"])
        self.assertEqual((self.folder / "gamesel.exe").read_bytes(), b"old game")

    def test_an_unreachable_server_is_reported(self) -> None:
        server = self.serve(f"v{NEW_VERSION}", b"")
        url = server.url
        server.close()
        self.servers.remove(server)
        result = self.run_update(url)
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertIn("update check failed", result.stdout)
        self.assert_player_files_kept()


if __name__ == "__main__":
    unittest.main()
