#!/bin/sh
# Everything: the types, the tests, and the example, held to what the README shows.
set -eu
cd "$(dirname "$0")"
blood check
blood test --engine native --release
blood build example.main -o note-example
mkdir -p build
./note-example >build/said
sed -n '/^\$ .\/note-example$/,/^```$/p' README.md | sed '1d;$d' >build/promised
diff build/promised build/said && echo "all is well"
