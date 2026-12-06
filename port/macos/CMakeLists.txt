# Native macOS build of the decompiled game code (Phase 1: every src/ unit compiles to an arm64 object).
#   cmake -S port/macos -B build/macos/cmake -G Ninja && ninja -C build/macos/cmake
# Linking a runnable app needs the later phases (data, RenderWare via librw, platform layer): see README.md.
cmake_minimum_required(VERSION 3.24)
project(gta_sa_macos LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS ON)
if(NOT CMAKE_OSX_ARCHITECTURES)
    set(CMAKE_OSX_ARCHITECTURES arm64)
endif()
set(CMAKE_OSX_DEPLOYMENT_TARGET 13.0)

get_filename_component(GTA_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
file(GLOB_RECURSE GTA_GAME_SOURCES CONFIGURE_DEPENDS "${GTA_ROOT}/src/*.cpp")

# The sources are MSVC's C++ dialect (they must compile byte-identically with MSVC 2010). -fms-compatibility
# accepts it (e.g. goto past initialised locals); it also defines _MSC_VER, which the macOS SDK must not see.
set(GTA_DIALECT
    -fms-extensions -fms-compatibility -fms-compatibility-version=19.40 -fdeclspec
    -fgnuc-version=4.2.1 -U_MSC_VER -U_MSC_FULL_VER -U_MSC_BUILD)

add_library(gta_game STATIC ${GTA_GAME_SOURCES})
# headers live next to their unit: every src/ folder that holds one is on the include path
file(GLOB_RECURSE GTA_SRC_HEADERS "${GTA_ROOT}/src/*.h")
set(GTA_SRC_INCLUDE_DIRS "")
foreach(h ${GTA_SRC_HEADERS})
    get_filename_component(d "${h}" DIRECTORY)
    list(APPEND GTA_SRC_INCLUDE_DIRS "${d}")
endforeach()
list(REMOVE_DUPLICATES GTA_SRC_INCLUDE_DIRS)
target_include_directories(gta_game PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/compat" "${GTA_ROOT}/include" ${GTA_SRC_INCLUDE_DIRS})
target_compile_options(gta_game PRIVATE
    ${GTA_DIALECT}
    -include "${CMAKE_CURRENT_SOURCE_DIR}/compat/msvc.h"
    -fno-strict-aliasing   # decompiled code reads floats as ints and the like
    -fwrapv                # MSVC's x86 integer overflow wraps; keep that behaviour
    -Wno-c++11-narrowing   # C++03 (MSVC 2010): narrowing in braces is allowed
    -Wno-address-of-temporary  # MSVC extension: &Func() on a returned temporary
    -w)
