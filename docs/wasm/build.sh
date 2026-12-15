#!/bin/sh
# Rebuilds railway.wasm from railway_core.c and then index.html.
# You only need this if you change railway_core.c. The zip already has the built files.
#
# Option A (recommended): clang with WebAssembly support
#   Mac:    brew install llvm lld      (Apple's own clang cannot build WebAssembly)
#   Ubuntu: sudo apt install clang lld
# Option B: Emscripten   (brew install emscripten) - see README.md
set -e
cd "$(dirname "$0")"

if command -v /opt/homebrew/opt/llvm/bin/clang >/dev/null 2>&1; then
  CLANG=/opt/homebrew/opt/llvm/bin/clang
  export PATH="/opt/homebrew/opt/llvm/bin:/opt/homebrew/bin:$PATH"
else
  CLANG=clang
fi

$CLANG --target=wasm32 -O2 -nostdlib -fno-builtin -Wall -Wextra \
  -Wl,--no-entry -Wl,--export-memory -o railway.wasm railway_core.c
python3 build_page.py
