from __future__ import annotations

from typing import Any, Callable


_PUNCT_VKS: dict[str, int] = {
    ";": 0xBA,
    "/": 0xBF,
    "`": 0xC0,
    "[": 0xDB,
    "\\": 0xDC,
    "]": 0xDD,
    "'": 0xDE,
    ",": 0xBC,
    ".": 0xBE,
    "-": 0xBD,
    "=": 0xBB,
}

XPAD_BUTTON_BITS: dict[str, int] = {
    "up": 0x0001,
    "down": 0x0002,
    "left": 0x0004,
    "right": 0x0008,
    "menu": 0x0010,
    "view": 0x0020,
    "ls": 0x0040,
    "rs": 0x0080,
    "lb": 0x0100,
    "rb": 0x0200,
    "a": 0x1000,
    "b": 0x2000,
    "x": 0x4000,
    "y": 0x8000,
}

XPAD_CANON_ORDER: tuple[tuple[str, int], ...] = (
    ("a", 0x1000),
    ("b", 0x2000),
    ("x", 0x4000),
    ("y", 0x8000),
    ("lb", 0x0100),
    ("rb", 0x0200),
    ("ls", 0x0040),
    ("rs", 0x0080),
    ("menu", 0x0010),
    ("view", 0x0020),
    ("up", 0x0001),
    ("down", 0x0002),
    ("left", 0x0004),
    ("right", 0x0008),
)

_XPAD_BUTTON_ALIASES: dict[str, str] = {
    "a": "a",
    "b": "b",
    "x": "x",
    "y": "y",
    "lb": "lb",
    "left_shoulder": "lb",
    "rb": "rb",
    "right_shoulder": "rb",
    "ls": "ls",
    "l3": "ls",
    "left_thumb": "ls",
    "rs": "rs",
    "r3": "rs",
    "right_thumb": "rs",
    "menu": "menu",
    "start": "menu",
    "view": "view",
    "back": "view",
    "select": "view",
    "up": "up",
    "dpad_up": "up",
    "dup": "up",
    "down": "down",
    "dpad_down": "down",
    "ddown": "down",
    "left": "left",
    "dpad_left": "left",
    "dleft": "left",
    "right": "right",
    "dpad_right": "right",
    "dright": "right",
}

_XPAD_STICK_DIRS: dict[str, tuple[str, int]] = {
    "ls_up": ("ly", 32767),
    "ls_down": ("ly", -32768),
    "ls_left": ("lx", -32768),
    "ls_right": ("lx", 32767),
    "rs_up": ("ry", 32767),
    "rs_down": ("ry", -32768),
    "rs_left": ("rx", -32768),
    "rs_right": ("rx", 32767),
}

_XPAD_RELEASE_AXIS_TOKENS: dict[str, tuple[str, ...]] = {
    "lt": ("lt",),
    "rt": ("rt",),
    "lx": ("lx",),
    "ly": ("ly",),
    "rx": ("rx",),
    "ry": ("ry",),
    "ls_up": ("ly",),
    "ls_down": ("ly",),
    "ls_left": ("lx",),
    "ls_right": ("lx",),
    "rs_up": ("ry",),
    "rs_down": ("ry",),
    "rs_left": ("rx",),
    "rs_right": ("rx",),
    "lstick": ("lx", "ly"),
    "rstick": ("rx", "ry"),
}

XPAD_ACTIONS = frozenset({"press", "hold", "set", "release", "clear", "script", "state"})


def parse_xpad_token(token: str, *, for_release: bool = False) -> dict[str, Any]:
    if not isinstance(token, str):
        raise ValueError(f"xpad input must be a string, got {type(token).__name__}")
    tok = token.strip()
    if not tok:
        raise ValueError("empty xpad input")
    low = tok.lower()

    if for_release:
        if low in _XPAD_BUTTON_ALIASES:
            return {"buttons": {_XPAD_BUTTON_ALIASES[low]}, "fields": set()}
        if low in _XPAD_RELEASE_AXIS_TOKENS:
            return {"buttons": set(), "fields": set(_XPAD_RELEASE_AXIS_TOKENS[low])}
        raise ValueError(f"unknown xpad input to release: {tok!r}")

    if "=" in tok:
        lhs, rhs = tok.split("=", 1)
        lhs_low = lhs.strip().lower()
        try:
            val = int(rhs.strip(), 0)
        except ValueError as exc:
            raise ValueError(f"invalid numeric value in xpad token: {tok!r}") from exc
        if lhs_low in ("lt", "rt"):
            if not (0 <= val <= 255):
                raise ValueError(f"trigger value out of range (0..255): {tok!r}")
            return {"buttons": set(), "triggers": {lhs_low: val}, "axes": {}}
        if lhs_low in ("lx", "ly", "rx", "ry"):
            if not (-32768 <= val <= 32767):
                raise ValueError(f"stick axis out of range (-32768..32767): {tok!r}")
            return {"buttons": set(), "triggers": {}, "axes": {lhs_low: val}}
        raise ValueError(f"unknown xpad axis/trigger: {lhs!r}")

    if low in ("lt", "rt"):
        return {"buttons": set(), "triggers": {low: 255}, "axes": {}}
    if low in _XPAD_STICK_DIRS:
        axis, val = _XPAD_STICK_DIRS[low]
        return {"buttons": set(), "triggers": {}, "axes": {axis: val}}
    if low in _XPAD_BUTTON_ALIASES:
        return {"buttons": {_XPAD_BUTTON_ALIASES[low]}, "triggers": {}, "axes": {}}

    raise ValueError(f"unknown xpad input: {tok!r}")


def _parse_step_header(text: str, pos: int) -> tuple[str, int, int, int]:
    n = len(text)
    unit = "ticks"
    if pos < n and text[pos] in ("f", "F"):
        unit = "frames"
        pos += 1
    elif pos < n and text[pos] in ("t", "T"):
        unit = "ms"
        pos += 1

    start_i = pos
    while pos < n and text[pos].isdigit():
        pos += 1
    if pos == start_i:
        raise ValueError("expected step start number")
    start = int(text[start_i:pos])

    count = 1
    if pos < n and text[pos] == "+":
        pos += 1
        dur_i = pos
        while pos < n and text[pos].isdigit():
            pos += 1
        if pos == dur_i:
            raise ValueError("expected duration after '+'")
        count = int(text[dur_i:pos])
        if count < 1:
            raise ValueError("step duration must be >= 1")

    if pos >= n or text[pos] != ":":
        raise ValueError("expected ':' after step timing")
    return unit, start, count, pos + 1


def parse_raw_script(script: str, kind: str) -> list[dict[str, Any]]:
    if not isinstance(script, str):
        raise ValueError("script must be a string")
    if kind != "xpad":
        raise ValueError(f"unknown script kind: {kind!r}")

    steps: list[dict[str, Any]] = []
    pos = 0
    n = len(script)

    while pos < n:
        while pos < n and script[pos] in " \t\r\n;":
            pos += 1
        if pos >= n:
            break
        if script[pos] == "#":
            while pos < n and script[pos] not in ";\r\n":
                pos += 1
            continue

        unit, start, count, pos = _parse_step_header(script, pos)
        tokens: list[str] = []
        while pos < n and script[pos] not in ";\r\n":
            while pos < n and script[pos] in " \t":
                pos += 1
            if pos >= n or script[pos] in ";\r\n":
                break
            if script[pos] == "#":
                while pos < n and script[pos] not in ";\r\n":
                    pos += 1
                break
            tok_start = pos
            while pos < n and script[pos] not in ",;\r\n \t#":
                pos += 1
            tokens.append(script[tok_start:pos])
            while pos < n and script[pos] in " \t":
                pos += 1
            if pos < n and script[pos] == "#":
                while pos < n and script[pos] not in ";\r\n":
                    pos += 1
                break
            if pos < n and script[pos] == ",":
                pos += 1

        if not tokens:
            raise ValueError(f"{kind} script step has no inputs")

        buttons: set[str] = set()
        triggers: dict[str, int] = {}
        axes: dict[str, int] = {}
        for t in tokens:
            parsed = parse_xpad_token(t)
            buttons |= parsed["buttons"]
            triggers.update(parsed["triggers"])
            axes.update(parsed["axes"])
        steps.append(
            {
                "unit": unit,
                "from": start,
                "count": count,
                "buttons": sorted(buttons),
                "triggers": triggers,
                "axes": axes,
            }
        )

        if pos < n and script[pos] in ";\r\n":
            pos += 1

    return steps


def compile_raw_sequence(
    tokens: list[str],
    kind: str,
    *,
    default_duration: int = 6,
    use_frames: bool = False,
) -> tuple[str, int]:
    if default_duration < 1:
        raise ValueError("default duration must be >= 1")
    items: list[str] = []
    for tok in tokens:
        items.extend(tok.split())
    if not items:
        raise ValueError(f"{kind} tap sequence must not be empty")

    prefix = "f" if use_frames else ""
    steps: list[str] = []
    offset = 0
    for item in items:
        low = item.lower()
        if low == "wait":
            raise ValueError("wait item requires :N (e.g. wait:30)")
        if low.startswith("wait:"):
            dur_str = item.split(":", 1)[1]
            try:
                dur = int(dur_str, 0)
            except ValueError as exc:
                raise ValueError(f"invalid wait duration: {dur_str!r}") from exc
            if dur < 0:
                raise ValueError(f"wait duration must be >= 0, got {dur}")
            offset += dur
            continue

        inputs = item
        dur = default_duration
        if ":" in item:
            left, right = item.rsplit(":", 1)
            if left.lower() != "vk":
                try:
                    dur = int(right, 0)
                except ValueError as exc:
                    raise ValueError(f"invalid duration for {left!r}: {right!r}") from exc
                inputs = left

        inputs = inputs.strip()
        if not inputs:
            raise ValueError(f"empty input specification in {item!r}")
        if dur < 1:
            raise ValueError(f"duration must be >= 1 in {item!r}")

        for sub in inputs.split(","):
            parse_xpad_token(sub)

        steps.append(f"{prefix}{offset}+{dur}:{inputs}")
        offset += dur

    if not steps:
        raise ValueError(f"{kind} tap sequence contains no inputs")

    return ";".join(steps), offset


def _is_int(val: Any) -> bool:
    return isinstance(val, int) and not isinstance(val, bool)


def _is_var_ref(val: Any) -> bool:
    return isinstance(val, str) and len(val) > 1 and val.startswith("$") and not val.startswith("$$")


def _validate_tap_list(
    seq: Any,
    loc: str,
    kind: str,
    validate_item_token: Callable[[str], None],
) -> list[str]:
    errors: list[str] = []
    if not isinstance(seq, list) or not seq:
        return [f"{loc}: 'tap' must be a non-empty list"]
    for i, item in enumerate(seq):
        if isinstance(item, str):
            s = item.strip()
            if not s:
                errors.append(f"{loc}[{i}]: entry cannot be empty")
                continue
            if _is_var_ref(s):
                continue
            if s.lower().startswith("wait:"):
                try:
                    if int(s.split(":", 1)[1], 0) < 0:
                        errors.append(f"{loc}[{i}]: wait duration must be >= 0")
                except ValueError:
                    errors.append(f"{loc}[{i}]: invalid wait duration {s!r}")
                continue
            for part in s.split(","):
                try:
                    validate_item_token(part)
                except ValueError as exc:
                    errors.append(f"{loc}[{i}]: {exc}")
        elif isinstance(item, list) and item:
            for b in item:
                if not isinstance(b, str) or not b.strip():
                    errors.append(f"{loc}[{i}]: items must be non-empty strings")
                elif not _is_var_ref(b):
                    try:
                        validate_item_token(b)
                    except ValueError as exc:
                        errors.append(f"{loc}[{i}]: {exc}")
        else:
            errors.append(f"{loc}[{i}]: expected string or non-empty list of strings")
    return errors


def val_xpad_step(
    step: dict[str, Any],
    loc: str,
    validate_common: Callable[..., list[str]],
) -> list[str]:
    errors = validate_common(
        step,
        loc,
        {"xpad", "ticks", "frames", "delay", "wait", "append"},
        allow_expect=True,
        allow_save=True,
        allow_errors=True,
        allow_timeout=True,
    )
    cfg = step["xpad"]

    if "ticks" in step and "frames" in step:
        errors.append(f"{loc}: specify either 'ticks' or 'frames', not both")
    for k in ("ticks", "frames"):
        if k in step and not (_is_var_ref(step[k]) or (_is_int(step[k]) and step[k] >= 1)):
            errors.append(f"{loc}: {k!r} must be an integer >= 1")
    if "delay" in step and not (_is_var_ref(step["delay"]) or (_is_int(step["delay"]) and step["delay"] >= 0)):
        errors.append(f"{loc}: 'delay' must be an integer >= 0")
    if "wait" in step and not isinstance(step["wait"], bool):
        errors.append(f"{loc}: 'wait' must be a boolean")
    if "append" in step and not isinstance(step["append"], bool):
        errors.append(f"{loc}: 'append' must be a boolean")

    def _check_btns(val: Any, bl: str, *, for_release: bool = False) -> None:
        if isinstance(val, str):
            if _is_var_ref(val):
                return
            for part in val.split(","):
                try:
                    parse_xpad_token(part, for_release=for_release)
                except ValueError as exc:
                    errors.append(f"{bl}: {exc}")
        elif isinstance(val, list) and val:
            for i, elem in enumerate(val):
                if not isinstance(elem, str) or not elem.strip():
                    errors.append(f"{bl}[{i}]: must be a non-empty string")
                elif not _is_var_ref(elem):
                    for part in elem.split(","):
                        try:
                            parse_xpad_token(part, for_release=for_release)
                        except ValueError as exc:
                            errors.append(f"{bl}[{i}]: {exc}")
        else:
            errors.append(f"{bl}: must be a non-empty string or list of strings")

    if isinstance(cfg, dict):
        allowed = {
            "action", "buttons", "button", "lt", "rt", "lx", "ly", "rx", "ry",
            "script", "tap", "ticks", "frames", "delay", "gap", "wait", "append",
        }
        for k in cfg:
            if k not in allowed:
                errors.append(f"{loc}.xpad: unexpected field {k!r}")
        if "ticks" in cfg and "frames" in cfg:
            errors.append(f"{loc}.xpad: specify either 'ticks' or 'frames', not both")
        for k in ("ticks", "frames"):
            if k in cfg and not (_is_var_ref(cfg[k]) or (_is_int(cfg[k]) and cfg[k] >= 1)):
                errors.append(f"{loc}.xpad.{k}: must be an integer >= 1")
        for k in ("delay", "gap"):
            if k in cfg and not (_is_var_ref(cfg[k]) or (_is_int(cfg[k]) and cfg[k] >= 0)):
                errors.append(f"{loc}.xpad.{k}: must be an integer >= 0")
        for k in ("wait", "append"):
            if k in cfg and not isinstance(cfg[k], bool):
                errors.append(f"{loc}.xpad.{k}: must be a boolean")
        for k in ("lt", "rt"):
            if k in cfg and not (_is_var_ref(cfg[k]) or (_is_int(cfg[k]) and 0 <= cfg[k] <= 255)):
                errors.append(f"{loc}.xpad.{k}: must be an integer in 0..255")
        for k in ("lx", "ly", "rx", "ry"):
            if k in cfg and not (_is_var_ref(cfg[k]) or (_is_int(cfg[k]) and -32768 <= cfg[k] <= 32767)):
                errors.append(f"{loc}.xpad.{k}: must be an integer in -32768..32767")

        if "script" in cfg:
            if not isinstance(cfg["script"], str):
                errors.append(f"{loc}.xpad.script: must be a string")
            elif not _is_var_ref(cfg["script"]):
                try:
                    parse_raw_script(cfg["script"], "xpad")
                except ValueError as exc:
                    errors.append(f"{loc}.xpad.script: {exc}")
        elif "tap" in cfg:
            errors.extend(_validate_tap_list(cfg["tap"], f"{loc}.xpad.tap", "xpad", lambda t: parse_xpad_token(t)))
        else:
            action = cfg.get("action")
            if action is not None and (not isinstance(action, str) or action.lower() not in XPAD_ACTIONS):
                errors.append(f"{loc}.xpad.action: must be one of {sorted(XPAD_ACTIONS)}")
            raw_btns = cfg.get("buttons", cfg.get("button"))
            has_analog = any(k in cfg for k in ("lt", "rt", "lx", "ly", "rx", "ry"))
            eff_action = (
                action.lower()
                if isinstance(action, str)
                else ("press" if (raw_btns is not None or has_analog) else "state")
            )
            if raw_btns is not None:
                _check_btns(raw_btns, f"{loc}.xpad.buttons", for_release=(eff_action == "release"))
            if eff_action in ("press", "hold") and raw_btns is None and not has_analog:
                errors.append(f"{loc}.xpad: action {eff_action!r} requires buttons, triggers, or stick axes")
    else:
        _check_btns(cfg, f"{loc}.xpad")

    return errors


def _wait_after(ctx: Any, total: int, use_frames: bool, timeout_ms: Any) -> dict[str, Any]:
    if use_frames:
        eff_timeout = ctx.default_timeout_ms(timeout_ms)
        reply = ctx.request("wait", frames=total + 2, timeout_ms=eff_timeout)
        if reply.get("timed_out"):
            raise RuntimeError(f"wait for {total + 2} frames timed out")
        return reply
    return ctx.advance_ticks(total + 2, timeout_ms)


def step_xpad(
    ctx: Any,
    step: dict[str, Any],
    substitute_vars: Callable[[Any, dict[str, Any]], Any],
    scenario_error_cls: type[Exception],
) -> tuple[str, dict[str, Any] | None]:
    cfg = step["xpad"]
    if not isinstance(cfg, dict):
        cfg = {"action": "press", "buttons": cfg}

    if "script" in cfg:
        script = str(substitute_vars(cfg["script"], ctx.vars))
        append = bool(cfg.get("append", step.get("append", False)))
        args: dict[str, Any] = {"script": script}
        if append:
            args["append"] = True
        reply = ctx.run_command_with_error_policy(step, "xpad", args)
        return f"xpad script {script}", reply

    if "tap" in cfg:
        use_frames = "frames" in cfg or "frames" in step
        default_dur = int(substitute_vars(cfg.get("frames" if use_frames else "ticks", step.get("frames" if use_frames else "ticks", 6)), ctx.vars))
        default_gap = int(substitute_vars(cfg.get("gap", 6), ctx.vars))
        prefix = "f" if use_frames else ""
        parts: list[str] = []
        cursor = 0
        last_end = 0
        labels: list[str] = []
        for item in cfg["tap"]:
            resolved = substitute_vars(item, ctx.vars)
            if isinstance(resolved, str) and resolved.strip().lower().startswith("wait:"):
                cursor += int(resolved.split(":", 1)[1], 0)
                continue
            btns_list = [str(resolved)] if not isinstance(resolved, list) else [str(x) for x in resolved]
            joined = ",".join(btns_list)
            parts.append(f"{prefix}{cursor}+{default_dur}:{joined}")
            labels.append(joined)
            last_end = cursor + default_dur
            cursor = last_end + default_gap
        script = ";".join(parts)
        append = bool(cfg.get("append", step.get("append", False)))
        reply = ctx.run_command_with_error_policy(step, "xpad", {"script": script, "append": append})
        if cfg.get("wait", step.get("wait", True)):
            try:
                reply = _wait_after(ctx, last_end, use_frames, step.get("timeout_ms"))
            except RuntimeError as exc:
                raise scenario_error_cls(str(exc)) from exc
            ctx.apply_expect_and_save(step, reply)
        return f"xpad tap {' -> '.join(labels)}", reply

    raw_btns = cfg.get("buttons", cfg.get("button"))
    has_analog = any(k in cfg for k in ("lt", "rt", "lx", "ly", "rx", "ry"))
    action = str(cfg.get("action") or ("press" if (raw_btns is not None or has_analog) else "state")).lower()
    args = {"action": action}
    desc_parts: list[str] = []
    if raw_btns is not None:
        resolved = substitute_vars(raw_btns, ctx.vars)
        btns_list = resolved if isinstance(resolved, list) else [str(resolved)]
        args["buttons"] = btns_list
        desc_parts.append(",".join(str(b) for b in btns_list))
    for k in ("lt", "rt", "lx", "ly", "rx", "ry"):
        if k in cfg:
            v = int(substitute_vars(cfg[k], ctx.vars))
            args[k] = v
            desc_parts.append(f"{k}={v}")

    use_frames = "frames" in cfg or "frames" in step
    dur = 6
    delay = 0
    if action == "press":
        if use_frames:
            dur = int(substitute_vars(cfg.get("frames", step.get("frames", 6)), ctx.vars))
            args["frames"] = dur
        else:
            dur = int(substitute_vars(cfg.get("ticks", step.get("ticks", 6)), ctx.vars))
            args["ticks"] = dur
        delay = int(substitute_vars(cfg.get("delay", step.get("delay", 0)), ctx.vars))
        if delay:
            args["delay"] = delay
        args["append"] = bool(cfg.get("append", step.get("append", True)))

    should_wait = action == "press" and bool(cfg.get("wait", step.get("wait", True)))
    if should_wait:
        reply = ctx.request("xpad", **args)
        try:
            reply = _wait_after(ctx, delay + dur, use_frames, step.get("timeout_ms"))
        except RuntimeError as exc:
            raise scenario_error_cls(str(exc)) from exc
        ctx.apply_expect_and_save(step, reply)
    else:
        reply = ctx.run_command_with_error_policy(step, "xpad", args)

    desc = f"xpad {action}" + (f" {' '.join(desc_parts)}" if desc_parts else "")
    return desc, reply
