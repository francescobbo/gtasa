#!/bin/sh
# Run Visual C++ 2.0 cl.exe (C compiler 9.00, 1994; older than Rich ids) under Wine, for the C parts of
# third_party/hasp (RSA's md5.c, built /Od to a listing that MASM assembles). No headers. Paths must be Z:\...
D=$(dirname "$(readlink -f "$0")")
export WINEPREFIX="$D/prefix" WINEDEBUG=-all
exec wine "$D/msvc-2.0/bin/CL.EXE" "$@"
