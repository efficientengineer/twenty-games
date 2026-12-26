#!/bin/bash
# native benchmark, server and the core as WebAssembly
set -e;cd "$(dirname "$0")";O=${OUT:-build};D=$(mktemp -d);mkdir -p $O
C="-O3 -Icore -ffp-contract=off -fno-math-errno -Wall -Wno-misleading-indentation -Wno-unused-function -Wno-parentheses $X"
for f in core/*.c bench.c server.c;do clang $C -march=native -c $f -o $D/$(basename $f .c).o & done;wait
clang $D/[!bs]*.o $D/bots.o $D/bench.o $D/stub.o -lm -o $O/bench;clang $D/[!bs]*.o $D/bots.o $D/stub.o $D/server.o -lm -lpthread -o $O/server
clang ${C/-O3/-Os} --target=wasm32 -nostdlib -msimd128 -mbulk-memory -Wl,-s -Wl,--no-entry -Wl,--export-dynamic -Wl,-z,stack-size=262144 -fvisibility=hidden wasm.c $(ls core/*.c|grep -v stub) -o $O/core.wasm
rm -r $D;ls -la $O/bench $O/server $O/core.wasm
