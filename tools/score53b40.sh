#!/usr/bin/env bash
# Score a full preprocessed candidate without replacing the experiment's base.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
exec "$root/mml" permute score mml_53B40 --file "${1:?supply a candidate C file}"
