#!/bin/sh
# tools/tune.sh tries runs menu : random search over the thoughtful bot's weights
python3 - "$1" <<'P' | xargs -P 8 -I{} sh -c 'echo "$(O={} ONLY=thoughtful node '"$(dirname "$0")"'/bots.js '"$2 $3"' | tail -1) {}"' | sort -k2 -n -r | head -8
import random,sys
random.seed(int(sys.argv[1]))
for i in range(int(sys.argv[1])):
  o=dict(risk=random.choice([1,2,4,8]),pts=random.choice([.5,1,2]),plan=random.choice([.2,.4,.6,.9]),dist=random.choice([.05,.1,.2,.4]),cross=random.choice([5,15,40]),reach=random.choice([120,170,250,400]),waste=random.choice([0,10,30]),hot=random.choice([0,1,2,4]),max=random.choice([2,3,4,5,7]),wait=random.choice([0,1,2,4]))
  print(','.join(f'{k}={v}' for k,v in o.items()))
P
