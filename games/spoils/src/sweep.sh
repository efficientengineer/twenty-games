one(){ T="$1" timeout 100 node bots.js ${2:-16} always,crown,keepOnly,mix > /tmp/a$$; T="$1" timeout 170 node bots.js ${3:-8} thoughtful >> /tmp/a$$; echo "== $1"; cut -c1-140 /tmp/a$$; }
one "$@"
