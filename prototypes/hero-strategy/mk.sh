#!/bin/sh
# joins src/ into the single page
cd "$(dirname "$0")" && { cat src/head.html 2>/dev/null; printf '<script id="sim">\n'; cat src/sim.js; echo '</script>'; cat src/view.html 2>/dev/null; } > index.html
