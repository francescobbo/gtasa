#!/bin/sh
# Run MSVC 16.00.40219.01 (VS2010 SP1) cl.exe under Wine with its own prefix.
# Headers/libs: VC (from KB2519277) + Windows SDK 7.1 (msvc/winsdk).
D=$(dirname "$(readlink -f "$0")")
W='Z:'"$(echo "$D" | tr / '\\')"
export WINEPREFIX="$D/prefix" WINEDEBUG=-all
export INCLUDE="$W\\msvc\\include;$W\\msvc\\winsdk\\Include"
export LIB="$W\\msvc\\lib;$W\\msvc\\winsdk\\Lib"
exec wine "$D/msvc/bin/cl.exe" "$@"
