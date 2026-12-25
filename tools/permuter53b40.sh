#!/usr/bin/env bash
# Foreground search. Ctrl+C stops this job without disturbing other experiments.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
exec "$root/mml" permute run mml_53B40 -j "${JOBS:-1}"
