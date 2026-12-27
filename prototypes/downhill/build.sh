#!/bin/bash
# the core of the game: C to WebAssembly. -Oz packs to 44 kB where -O3 takes 72, and a frame takes .041 ms where it takes .037. X: more compiler flags
cd "$(dirname "$0")";clang -Oz --target=wasm32 -nostdlib -msimd128 -mbulk-memory -mnontrapping-fptoint -ffp-contract=off -fno-math-errno -fno-builtin -Wall -Wno-misleading-indentation -Wno-parentheses -Wno-unused-function -Wno-unused-variable -Wno-dangling-else -Wno-unused-but-set-variable -Wl,-s -Wl,--no-entry -Wl,-z,stack-size=262144 $X core/game.c -o core.wasm && ls -la core.wasm | awk '{print $5,$9}'
