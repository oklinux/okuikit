#!/bin/sh
# Make a minimal prefix that lets WebKitHBD's FindCairoHBD.cmake accept the
# system Cairo library as if it were the HiCairo/HBD fork.
#
# Usage: tools/make-cairohbd-shim.sh <output-prefix>
# Then pass -DCMAKE_PREFIX_PATH="<output-prefix>" to CMake.
set -eu

out=${1:?usage: $0 <output-prefix>}
libdir=$(pkg-config --variable=libdir cairo 2>/dev/null || true)
if [ -z "$libdir" ]; then
    echo "make-cairohbd-shim: pkg-config could not find cairo" >&2
    exit 1
fi
if [ ! -f "$libdir/libcairo.so.2" ] && [ ! -f "$libdir/libcairo.so" ]; then
    echo "make-cairohbd-shim: no libcairo.so/libcairo.so.2 in $libdir" >&2
    exit 1
fi
mkdir -p "$out/lib"
ln -sfn "$libdir/libcairo.so.2" "$out/lib/libcairohbd.so" 2>/dev/null || \
    ln -sfn "$libdir/libcairo.so" "$out/lib/libcairohbd.so"
echo "created $out/lib/libcairohbd.so -> $(readlink "$out/lib/libcairohbd.so")"
