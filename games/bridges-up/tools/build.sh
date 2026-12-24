#!/bin/sh
# needs: npm i three esbuild in $DEPS
cd "$(dirname "$0")/.." && NODE_PATH="$DEPS/node_modules" "$DEPS/node_modules/.bin/esbuild" src/main.js --bundle --minify --legal-comments=inline --format=iife --outfile=/tmp/bup.js --log-level=warning &&
node -e "const f=require('fs');f.writeFileSync('index.html',f.readFileSync('src/shell.html','utf8').replace('/*BUNDLE*/',()=>f.readFileSync('/tmp/bup.js','utf8').replace(/<\/script/g,'<\\\\/script')))" && ls -l index.html
