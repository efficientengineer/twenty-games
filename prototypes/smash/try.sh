#!/bin/bash
O=/tmp/claude-0/s/740190743962/scratchpad/sb
clang -O2 -g -Icore -I. -ffp-contract=off -fno-math-errno -march=native -Wall -Wno-misleading-indentation -Wno-parentheses -Wno-unused bench.c core/*.c -lm -o $O || exit 1
for n in 8 16 32 60; do timeout 60 $O $n 3 & done; wait
