#!/bin/bash
# the core as WebAssembly, put into one page
set -e;cd "$(dirname "$0")";mkdir -p build
clang -Os -Icore -I. -ffp-contract=off -fno-math-errno -w --target=wasm32 -nostdlib -msimd128 -mbulk-memory -Wl,-s -Wl,--no-entry -Wl,--export-dynamic -Wl,-z,stack-size=262144 -fvisibility=hidden wasm.c core/*.c -o build/core.wasm
node -e "const f=require('fs');f.writeFileSync('build/index.html',f.readFileSync('page.html','utf8').replace('@@WASM@@',()=>f.readFileSync('build/core.wasm').toString('base64')))"
ls -la build
