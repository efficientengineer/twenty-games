#!/bin/bash
# r.sh N "bots K=V .." ...   runs two at a time
cd "$(dirname "$0")/.."; N=$1; shift; printf '%s\n' "$@" | xargs -P2 -I{} sh -c "timeout ${TO:-100} node dev/bots.js $N {}"
