from __future__ import annotations

import os
import time
from typing import Any, Sequence

from . import paths
from .client import HarnessClient, HarnessError
from .png import bmp_to_png

DEFAULT_SETTLE_FRAMES = 3
UNTIL_CHOICES = ("ready", "playable")
DEFAULT_UNTIL = "playable"


def is_ready(state: dict[str, Any]) -> bool:
    if "ready" in state:
        return bool(state["ready"])
    return (
        state.get("flow_state_name") == "playing"
        and bool(state.get("hero_present"))
        and not state.get("movie_playing")
    )


def is_playable(state: dict[str, Any]) -> bool:
    if "playable" in state:
        return bool(state["playable"])
    return is_ready(state)


def is_reached(state: dict[str, Any], until: str = DEFAULT_UNTIL) -> bool:
    if until == "ready":
        return is_ready(state)
    if until == "playable":
        return is_playable(state)
    raise HarnessError(f"until must be one of {UNTIL_CHOICES}, got {until!r}")


def wait_ready(
    client: HarnessClient,
    timeout: float = 120.0,
    poll: float = 0.1,
    level: str | None = None,
    until: str = "ready",
) -> dict[str, Any]:
    if until not in UNTIL_CHOICES:
        raise HarnessError(f"until must be one of {UNTIL_CHOICES}, got {until!r}")
    deadline = time.monotonic() + timeout
    last: dict[str, Any] = {}
    while True:
        try:
            last = client.request("game_state")
            in_level = level is None or str(last.get("level", "")).lower() == level.lower()
            if in_level and is_reached(last, until):
                return last
        except HarnessError as exc:
            last = {"error": str(exc)}
        if time.monotonic() >= deadline:
            raise HarnessError(f"not {until} within {timeout:g} s", last)
        time.sleep(poll)


def take_png(client: HarnessClient, png_path: str, timeout_ms: int = 20000) -> dict[str, Any]:
    png_path = os.path.abspath(os.path.expanduser(png_path))
    parent = os.path.dirname(png_path)
    if parent:
        os.makedirs(parent, exist_ok=True)
    bmp_path = png_path + ".tmp.bmp"
    reply = client.request("screenshot", path=paths.to_game_path(bmp_path), timeout_ms=timeout_ms)
    try:
        bmp_to_png(bmp_path, png_path)
    finally:
        try:
            os.remove(bmp_path)
        except OSError:
            pass
    return {"path": png_path, "width": reply.get("width"), "height": reply.get("height"), "frame": reply.get("frame")}


def goto(
    client: HarnessClient,
    level: str | None = None,
    *,
    snapshot: str | None = None,
    game: str | None = None,
    pos: Sequence[float] | None = None,
    from_level: str | None = None,
    settle_frames: int = DEFAULT_SETTLE_FRAMES,
    shot: str | None = None,
    timeout: float = 120.0,
    snapshots_root: str | None = None,
    until: str = DEFAULT_UNTIL,
) -> dict[str, Any]:
    if until not in UNTIL_CHOICES:
        raise HarnessError(f"until must be one of {UNTIL_CHOICES}, got {until!r}")
    if level and snapshot:
        raise HarnessError("specify either level or snapshot, not both")
    if snapshot:
        from . import snapshot as _snapshot

        return _snapshot.load_snapshot(
            client,
            snapshot,
            game=game,
            pos=pos,
            settle_frames=settle_frames,
            shot=shot,
            timeout=timeout,
            root=snapshots_root,
            until=until,
        )
    t0 = time.monotonic()
    out: dict[str, Any] = {"ok": True}
    if client.request("status").get("paused"):
        raise HarnessError("the game is paused: resume it first (a level cannot load while the game thread is parked)")
    if level:
        current = str(client.request("game_state").get("level", ""))
        if current.lower() != level.lower():
            args: dict[str, Any] = {"name": level}
            if from_level:
                args["from"] = from_level
            out["load"] = client.request("level_load", **args)
        state = wait_ready(client, timeout=timeout, level=level, until=until)
    else:
        state = wait_ready(client, timeout=timeout, until=until)
    out["load_s"] = round(time.monotonic() - t0, 2)
    if pos is not None:
        x, y, z = (float(v) for v in pos)
        client.request("hero_warp", x=x, y=y, z=z)
        client.request("wait", frames=2, timeout_ms=10000)
        state = wait_ready(client, timeout=timeout, until=until)
    if settle_frames > 0:
        client.request("wait", frames=int(settle_frames), timeout_ms=max(10000, settle_frames * 200))
        state = client.request("game_state")
    if shot:
        out["shot"] = take_png(client, shot)
    out["total_s"] = round(time.monotonic() - t0, 2)
    keys = ("level", "flow_state_name", "ready", "playable", "screen_cover", "controls_locked",
            "camera_blending", "menu_open", "info_popup", "hero_pos", "hero_health", "camera_pos")
    out["state"] = {k: state[k] for k in keys if k in state}
    return out
