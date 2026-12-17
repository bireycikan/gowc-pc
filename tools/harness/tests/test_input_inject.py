from __future__ import annotations

import contextlib
import io
import json
import os
import sys
import tempfile
import unittest

_HARNESS_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
if _HARNESS_ROOT not in sys.path:
    sys.path.insert(0, _HARNESS_ROOT)

from gowc_harness import cli, input_inject, mcp_server, scenario
from gowc_harness.client import HarnessClient
from gowc_harness.mock_game import MockGame


def _run_cli(argv: list[str]) -> tuple[int, dict]:
    buf_out = io.StringIO()
    buf_err = io.StringIO()
    with contextlib.redirect_stdout(buf_out), contextlib.redirect_stderr(buf_err):
        rc = cli.main(argv)
    text = buf_out.getvalue().strip()
    return rc, json.loads(text) if text else {}


class TestXpadParsing(unittest.TestCase):

    def test_xpad_tokens(self) -> None:
        p = input_inject.parse_xpad_token("a")
        self.assertEqual(p["buttons"], {"a"})
        p = input_inject.parse_xpad_token("dpad_down")
        self.assertEqual(p["buttons"], {"down"})
        p = input_inject.parse_xpad_token("start")
        self.assertEqual(p["buttons"], {"menu"})
        p = input_inject.parse_xpad_token("back")
        self.assertEqual(p["buttons"], {"view"})
        p = input_inject.parse_xpad_token("lt")
        self.assertEqual(p["triggers"], {"lt": 255})
        p = input_inject.parse_xpad_token("rt=128")
        self.assertEqual(p["triggers"], {"rt": 128})
        p = input_inject.parse_xpad_token("ls_up")
        self.assertEqual(p["axes"], {"ly": 32767})
        p = input_inject.parse_xpad_token("lx=-16000")
        self.assertEqual(p["axes"], {"lx": -16000})

        r = input_inject.parse_xpad_token("lstick", for_release=True)
        self.assertEqual(r["fields"], {"lx", "ly"})

    def test_xpad_invalid_tokens(self) -> None:
        for bad in ("", "cross", "lt=256", "lt=-1", "lx=40000", "ry=-40000", "foo=1"):
            with self.assertRaises(ValueError, msg=f"expected ValueError for {bad!r}"):
                input_inject.parse_xpad_token(bad)

    def test_parse_raw_xpad_script(self) -> None:
        script = "0+6:a,lb;f10+4:down,lt=200,lx=-12000 # move"
        steps = input_inject.parse_raw_script(script, "xpad")
        self.assertEqual(len(steps), 2)
        self.assertEqual(steps[0]["unit"], "ticks")
        self.assertEqual(steps[0]["buttons"], ["a", "lb"])
        self.assertEqual(steps[1]["unit"], "frames")
        self.assertEqual(steps[1]["buttons"], ["down"])
        self.assertEqual(steps[1]["triggers"], {"lt": 200})
        self.assertEqual(steps[1]["axes"], {"lx": -12000})

        for bad in ("0+0:a", "0+6:cross", "0+6:lt=999"):
            with self.assertRaises(ValueError, msg=f"expected ValueError for {bad!r}"):
                input_inject.parse_raw_script(bad, "xpad")

    def test_compile_raw_sequence_ticks_and_frames(self) -> None:
        script, total = input_inject.compile_raw_sequence(
            ["a wait:10 down:4 b"], "xpad", default_duration=6, use_frames=False
        )
        self.assertEqual(script, "0+6:a;16+4:down;20+6:b")
        self.assertEqual(total, 26)
        with self.assertRaises(ValueError):
            input_inject.parse_raw_script("0+6:a", "key")

        xscript, xtotal = input_inject.compile_raw_sequence(
            ["down wait:4 a,rb:8 lt=200:5"], "xpad", default_duration=6, use_frames=True
        )
        self.assertEqual(xscript, "f0+6:down;f10+8:a,rb;f18+5:lt=200")
        self.assertEqual(xtotal, 23)


class TestCLIRawInput(unittest.TestCase):
    def setUp(self) -> None:
        self.mock = MockGame(port=0, game="gow1").start()
        self.port_args = ["--port", str(self.mock.port)]

    def tearDown(self) -> None:
        self.mock.stop()

    def test_cli_xpad_hold_set_release_press_script_tap(self) -> None:
        rc, out = _run_cli(self.port_args + ["xpad", "hold", "a", "--lt", "200", "--lx", "-16000"])
        self.assertEqual(rc, 0, out)
        self.assertTrue(out["held"]["active"])
        self.assertEqual(out["held"]["buttons"], ["a"])
        self.assertEqual(out["held"]["lt"], 200)
        self.assertEqual(out["held"]["lx"], -16000)

        rc, out = _run_cli(self.port_args + ["xpad", "release", "a", "lt"])
        self.assertEqual(rc, 0, out)
        self.assertEqual(out["held"]["buttons"], [])
        self.assertEqual(out["held"]["lt"], 0)
        self.assertEqual(out["held"]["lx"], -16000)

        rc, out = _run_cli(self.port_args + ["xpad", "set", "b", "--ry", "32767"])
        self.assertEqual(rc, 0, out)
        self.assertEqual(out["held"]["buttons"], ["b"])
        self.assertEqual(out["held"]["lx"], 0)
        self.assertEqual(out["held"]["ry"], 32767)

        rc, out = _run_cli(self.port_args + ["xpad", "clear"])
        self.assertEqual(rc, 0, out)
        self.assertFalse(out["held"]["active"])

        rc, out = _run_cli(self.port_args + ["xpad", "press", "a", "--frames", "2", "--wait"])
        self.assertEqual(rc, 0, out)
        self.assertIn("frame", out)

        rc, out = _run_cli(self.port_args + ["xpad", "script", "0+4:down;f5+3:a,rt=255"])
        self.assertEqual(rc, 0, out)
        self.assertEqual(out["queued_steps"], 2)

        rc, out = _run_cli(self.port_args + ["xpad", "tap", "down wait:2 a", "--default-ticks", "2", "--wait"])
        self.assertEqual(rc, 0, out)
        self.assertEqual(out["script"], "0+2:down;4+2:a")
        self.assertEqual(out["total_ticks"], 6)


class TestMCPRawInput(unittest.TestCase):
    def setUp(self) -> None:
        self.mock = MockGame(port=0, game="gow1").start()
        self.server = mcp_server.HarnessMCPServer(host="127.0.0.1", port=self.mock.port)

    def tearDown(self) -> None:
        self.server.close()
        self.mock.stop()

    def test_mcp_xpad_tool_and_no_key_tool(self) -> None:
        tool_names = {t["name"] for t in self.server.list_tools()}
        self.assertNotIn("gowc_key", tool_names)
        self.assertIn("gowc_xpad", tool_names)

        res = self.server.call_tool("gowc_xpad", {"action": "set", "buttons": ["a", "rb"], "lt": 180, "ly": 32767})
        self.assertFalse(res["isError"], res)
        body = json.loads(res["content"][0]["text"])
        self.assertEqual(body["held"]["buttons"], ["a", "rb"])
        self.assertEqual(body["held"]["lt"], 180)
        self.assertEqual(body["held"]["ly"], 32767)

        res = self.server.call_tool("gowc_xpad", {"script": "0+4:down;f4+2:a"})
        self.assertFalse(res["isError"], res)
        body = json.loads(res["content"][0]["text"])
        self.assertEqual(body["queued_steps"], 2)

        res = self.server.call_tool("gowc_xpad", {"action": "clear"})
        self.assertFalse(res["isError"], res)


class TestScenarioRawInput(unittest.TestCase):
    def test_validate_xpad_steps_and_reject_key(self) -> None:
        good = {
            "name": "raw_input_valid",
            "steps": [
                {"xpad": "a", "ticks": 4, "wait": True},
                {"xpad": ["down", "lt=200"], "frames": 2, "wait": True},
                {"xpad": {"action": "hold", "buttons": ["a"], "lx": -12000}},
                {"xpad": {"action": "set", "rt": 255, "ly": 32767}},
                {"xpad": {"action": "release", "buttons": ["a", "lstick"]}},
                {"xpad": {"script": "0+4:down;f5+3:a"}},
                {"xpad": {"tap": ["down", "wait:4", "a"], "ticks": 2, "wait": True}},
            ],
        }
        self.assertEqual(scenario.validate(good), [])

        bad = {
            "name": "raw_input_invalid",
            "steps": [
                {"key": "F1"},
                {"xpad": "cross"},
                {"xpad": {"action": "hold", "lt": 300}},
                {"xpad": {"action": "press"}},
            ],
        }
        errs = scenario.validate(bad)
        self.assertGreaterEqual(len(errs), 4, errs)
        self.assertTrue(any("key" in e for e in errs), errs)

    def test_run_xpad_scenario_against_mock(self) -> None:
        scen = {
            "name": "raw_input_run",
            "steps": [
                {"xpad": {"action": "hold", "buttons": ["a"], "lt": 200, "lx": 16000},
                 "expect": {"held.active": True, "held.lt": 200, "held.lx": 16000}},
                {"xpad": {"action": "release"}, "expect": {"held.active": False}},
                {"xpad": "down", "frames": 2, "wait": True},
                {"xpad": {"script": "0+2:up;f3+2:a"}, "expect": {"queued_steps": 2}},
                {"xpad": {"tap": ["down", "wait:2", "a"], "frames": 2, "wait": True}},
            ],
        }
        with MockGame(port=0, game="gow1") as mock, tempfile.TemporaryDirectory() as tmp:
            with HarnessClient("127.0.0.1", mock.port) as client:
                ok = scenario.run(scen, client, out_dir=tmp, log=lambda *a, **kw: None)
                self.assertTrue(ok)
                self.assertGreaterEqual(len(mock.xpad_events), 5)


if __name__ == "__main__":
    unittest.main()
