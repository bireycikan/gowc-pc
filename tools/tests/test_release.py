from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

import release


class VersionFiles(unittest.TestCase):
    def setUp(self) -> None:
        self._tmp = tempfile.TemporaryDirectory()
        tmp = Path(self._tmp.name)
        self.cmake = tmp / "CMakeLists.txt"
        self.toml = tmp / "Cargo.toml"
        self.lock = tmp / "Cargo.lock"
        self.cmake.write_text('project(x)\nset(GOWC_VERSION "0.1.10")\n', encoding="utf-8")
        self.toml.write_text('[package]\nname = "gowc-launcher"\nversion = "0.1.10"\n\n[dependencies]\n'
                             'iced = { version = "0.14" }\n', encoding="utf-8")
        self.lock.write_text('[[package]]\nname = "aaa"\nversion = "9.9.9"\n\n[[package]]\n'
                             'name = "gowc-launcher"\r\nversion = "0.1.10"\n', encoding="utf-8", newline="")
        self.files = (
            (self.cmake, release._CMAKE_VERSION),
            (self.toml, release._TOML_VERSION),
            (self.lock, release._LOCK_VERSION),
        )
        self._root = release.ROOT
        release.ROOT = tmp

    def tearDown(self) -> None:
        release.ROOT = self._root
        self._tmp.cleanup()

    def test_reads_the_one_version(self) -> None:
        self.assertEqual(release.current_version(self.files), "0.1.10")

    def test_bump_changes_only_the_port_version(self) -> None:
        release.set_version("0.2.0", self.files)
        self.assertEqual(release.current_version(self.files), "0.2.0")
        self.assertIn('version = "0.14"', self.toml.read_text(encoding="utf-8"))
        lock = self.lock.read_bytes().decode("utf-8")
        self.assertIn('version = "9.9.9"', lock)
        self.assertIn('name = "gowc-launcher"\r\nversion = "0.2.0"', lock)

    def test_disagreeing_versions_are_an_error(self) -> None:
        self.cmake.write_text('set(GOWC_VERSION "0.1.9")\n', encoding="utf-8")
        with self.assertRaises(release.ReleaseError):
            release.current_version(self.files)

    def test_bump_wants_three_numbers(self) -> None:
        with self.assertRaises(release.ReleaseError):
            release.set_version("v0.2", self.files)


class PackageChecks(unittest.TestCase):
    def test_finds_local_paths_in_any_slash_and_case(self) -> None:
        env = {"USERPROFILE": r"C:\Users\Someone"}
        needles = release.local_path_needles(env, root=Path(r"D:\src\gowc-pc"))
        self.assertTrue(release.find_local_paths(b"x c:/users/someone/.cargo/registry y", needles))
        self.assertTrue(release.find_local_paths(b"D:\\SRC\\gowc-pc\\src\\a.cpp", needles))
        self.assertTrue(release.find_local_paths("C:\\Users\\Someone".encode("utf-16-le"), needles))
        self.assertFalse(release.find_local_paths(b"src/platform/rsx/d3d12.cpp cargo\\registry user32.dll", needles))

    def test_system_dlls(self) -> None:
        with tempfile.TemporaryDirectory() as d:
            system = Path(d)
            (system / "d3d12.dll").write_bytes(b"")
            self.assertTrue(release.is_system_dll("api-ms-win-crt-heap-l1-1-0.dll", system))
            self.assertTrue(release.is_system_dll("d3d12.dll", system))
            self.assertFalse(release.is_system_dll("SDL2.dll", system))

    def test_package_name(self) -> None:
        self.assertEqual(release.package_name("0.1.10"), "gowc-pc-0.1.10-windows-x64")


if __name__ == "__main__":
    unittest.main()
