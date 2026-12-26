#!/bin/bash
# builds a small check: tools/c.sh drop|behind|bite
cd "$(dirname "$0")/..";for t in "$@";do clang -O2 -ffp-contract=off -w core/sim.c core/bots.c core/drop.c core/prey.c tools/$t.c -lm -o build/$t;done
