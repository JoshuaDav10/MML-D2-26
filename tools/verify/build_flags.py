"""Read the real per-target flags for both clean checks and single-file trials."""

import re
from pathlib import Path


def flags(key, stage, root=Path(".")):
    if stage:
        text = (root / "tools/buildoverlay.py").read_text()
        lines = re.findall("^" + key + r'\s*= "([^"]+)"', text, re.M)
    else:
        text = (root / "Makefile").read_text()
        lines = re.findall("^" + key + r" *\+= (.+)", text, re.M)
    if not lines:
        raise ValueError(f"Missing build flags for {key}")
    return " ".join(lines).split()
