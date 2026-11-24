#!/bin/sh
# Run MSVC 16.00.40219.01 (VS2010 SP1) cl.exe under Wine with its own prefix.
D=$(dirname "$(readlink -f "$0")")
export WINEPREFIX="$D/prefix" WINEDEBUG=-all
export INCLUDE='Z:'"$(echo "$D" | tr / '\\')"'\msvc\include'
export LIB='Z:'"$(echo "$D" | tr / '\\')"'\msvc\lib'
exec wine "$D/msvc/bin/cl.exe" "$@"
