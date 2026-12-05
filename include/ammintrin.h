// Empty stand-in for the SSE4A header: the toolchain in msvc/ lacks it, and <memory> (so <vector>) pulls in
// <intrin.h>, which includes it. Nothing here uses SSE4A intrinsics.
#pragma once
