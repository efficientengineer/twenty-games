#!/bin/sh
set -e;cd "$(dirname "$0")";mkdir -p build
C="-ffp-contract=off -fno-math-errno -Wall -Wno-misleading-indentation -Wno-unused-function -Wno-parentheses"
${CC:-clang} ${O:--O3} $C $X bench2.c core/*.c -lm -o build/b2
