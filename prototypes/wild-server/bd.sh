#!/bin/sh
cd "$(dirname "$0")";rm -rf build/o;mkdir -p build/o;for f in core/*.c;do gcc -ffp-contract=off -O1 -g -fsanitize=address,undefined -c $f -o build/o/$(basename $f .c).o & done;wait;gcc -I. -O1 -g -fsanitize=address,undefined $1 build/o/*.o -lm -o $2
