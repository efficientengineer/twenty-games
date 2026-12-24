#!/bin/sh
# tools/par.sh runs menu : one process per bot
for b in ${BOTS:-random never always_nearest_blind nearest same_as_last only_blue different thoughtful}; do echo $b; done | xargs -P 8 -I{} env ONLY={} node "$(dirname "$0")/bots.js" $1 $2 | grep -v ofBest | sort
