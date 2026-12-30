#!/bin/sh
# Everything: the types, the tests, and the example, held to what the README shows.
set -eu
cd "$(dirname "$0")"
want=$(cat .blood-version); have=$(blood --version 2>/dev/null | awk 'NR == 1 { print $2 }')
[ "$have" = "$want" ] || { echo "test.sh: this needs Blood $want (https://github.com/anomalyco/blood/releases), and blood here is ${have:-missing}" >&2; exit 2; }
blood check
blood test --engine native --release
blood build example.main -o note-example
mkdir -p build
./note-example >build/said
sed -n '/^\$ .\/note-example$/,/^```$/p' README.md | sed '1d;$d' >build/promised
diff build/promised build/said
# a table from an open font. FONT says which, where this isn't Ubuntu
font=${FONT:-/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf}
if pkg-config --exists harfbuzz 2>/dev/null && [ -f "$font" ]; then
    cc tools/table.c -o build/table $(pkg-config --cflags --libs harfbuzz)
    build/table "$font" "a garden" >build/table.txt
    head -5 build/table.txt; [ -s build/table.txt ]
elif [ -n "${CI:-}" ]; then echo "FAILED: no HarfBuzz or no $font, to make a table with"; exit 1
else echo "skipped: a table from a font, which needs HarfBuzz and a font (FONT)"; fi
echo "all is well"
