#!/bin/sh
cd "$(dirname "$0")";D=$(mktemp -d);for f in core/*.c bench2.c;do clang -Icore -I. -ffp-contract=off -fno-math-errno -march=native ${O:--O3} -w -c $f -o $D/$(basename $f .c).o & done;wait;clang $D/*.o -lm -o ${1:-build/b2};rm -r $D
