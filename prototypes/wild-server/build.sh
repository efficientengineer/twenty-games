#!/bin/sh
# native benchmark, server and the core as WebAssembly
set -e;cd "$(dirname "$0")";O=${OUT:-build};mkdir -p $O
C="-O3 -ffp-contract=off -fno-math-errno -Wall -Wno-misleading-indentation -Wno-unused-function"
clang $C -march=native bench.c core.c -lm -o $O/bench
[ -f server.c ]&&clang $C -march=native server.c core.c -lm -lpthread -o $O/server
[ -f wasm.c ]&&clang $C --target=wasm32 -nostdlib -msimd128 -mbulk-memory -Wl,--no-entry -Wl,--export-dynamic -Wl,-z,stack-size=65536 -fvisibility=hidden wasm.c core.c -o $O/core.wasm
ls -la $O
