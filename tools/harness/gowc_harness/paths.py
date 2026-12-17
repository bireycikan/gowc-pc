from __future__ import annotations

import os


def to_game_path(host_path: str) -> str:
    return os.path.abspath(os.path.expanduser(host_path))


def to_host_path(game_path: str) -> str:
    return game_path
