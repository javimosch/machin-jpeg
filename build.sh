#!/usr/bin/env bash
set -euo pipefail
MACHIN="${MACHIN:-machin}"
"$MACHIN" encode huff.src idct.src upsamp.src jpeg.src > jpeg.mfl
"$MACHIN" build jpeg.mfl -o machin-jpeg
echo "built ./machin-jpeg"
