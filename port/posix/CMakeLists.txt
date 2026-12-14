# Native macOS build of the decompiled game code (Phase 1: every src/ unit compiles to an arm64 object).
#   cmake -S port/posix -B build/macos/cmake -G Ninja && ninja -C build/macos/cmake
# Linking a runnable app needs the later phases (data, RenderWare via librw, platform layer): see README.md.
cmake_minimum_required(VERSION 3.24)
project(gta_sa_macos LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS ON)
if(APPLE)
    if(NOT CMAKE_OSX_ARCHITECTURES)
        set(CMAKE_OSX_ARCHITECTURES arm64)
    endif()
    set(CMAKE_OSX_DEPLOYMENT_TARGET 13.0)
else()
    # Linux: the original's char is signed (MSVC x86); arm64 Linux makes it unsigned (jpeg-6b sets its own, below)
    add_compile_options(-fsigned-char)
endif()

# AddressSanitizer build (a separate build dir): -DGTA_ASAN=ON. Finds out-of-bounds writes such as a 32-bit layout
# written into a 64-bit struct; about 2-3x slower.
option(GTA_ASAN "Build everything with -fsanitize=address" OFF)
if(GTA_ASAN)
    add_compile_options(-fsanitize=address -fsanitize-recover=address -fno-omit-frame-pointer -g1)  # recover: ASAN_OPTIONS=halt_on_error=0 keeps going after the original's own out-of-bounds reads
    add_link_options(-fsanitize=address)
endif()

get_filename_component(GTA_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
file(GLOB_RECURSE GTA_GAME_SOURCES CONFIGURE_DEPENDS "${GTA_ROOT}/src/*.cpp")

# The sources are MSVC's C++ dialect (they must compile byte-identically with MSVC 2010). -fms-compatibility
# accepts it (e.g. goto past initialised locals); it also defines _MSC_VER, which the macOS SDK must not see.
set(GTA_DIALECT
    -fms-extensions -fms-compatibility -fms-compatibility-version=19.40 -fdeclspec
    -fgnuc-version=4.2.1 -U_MSC_VER -U_MSC_FULL_VER -U_MSC_BUILD)

# RenderWare on librw (rw/): compiled like the game, linked into it and into the port's tests
file(GLOB GTA_PORT_RW_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/rw/*.cpp"
     "${CMAKE_CURRENT_SOURCE_DIR}/game/*.cpp")  # game/: port-only code that uses the game's headers
add_library(gta_rw OBJECT ${GTA_PORT_RW_SOURCES})
# the game's hand-written static initializers, called from main before WinMain (initializers.py)
set(GTA_INITIALIZERS_CPP "${CMAKE_CURRENT_BINARY_DIR}/game_initializers.cpp")
add_custom_command(OUTPUT "${GTA_INITIALIZERS_CPP}"
    COMMAND python3 "${CMAKE_CURRENT_SOURCE_DIR}/initializers.py" "${GTA_ROOT}/src" "${GTA_INITIALIZERS_CPP}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/initializers.py" ${GTA_GAME_SOURCES})
add_library(gta_game STATIC ${GTA_GAME_SOURCES} "${GTA_INITIALIZERS_CPP}" $<TARGET_OBJECTS:gta_rw>)
# headers live next to their unit: every src/ folder that holds one is on the include path
file(GLOB_RECURSE GTA_SRC_HEADERS "${GTA_ROOT}/src/*.h")
set(GTA_SRC_INCLUDE_DIRS "")
foreach(h ${GTA_SRC_HEADERS})
    get_filename_component(d "${h}" DIRECTORY)
    list(APPEND GTA_SRC_INCLUDE_DIRS "${d}")
endforeach()
list(REMOVE_DUPLICATES GTA_SRC_INCLUDE_DIRS)
set(GTA_GAME_FLAGS
    ${GTA_DIALECT}
    -include "${CMAKE_CURRENT_SOURCE_DIR}/compat/msvc.h"
    -fno-strict-aliasing   # decompiled code reads floats as ints and the like
    -fwrapv                # MSVC's x86 integer overflow wraps; keep that behaviour
    -Wno-c++11-narrowing   # C++03 (MSVC 2010): narrowing in braces is allowed
    -Wno-address-of-temporary  # MSVC extension: &Func() on a returned temporary
    -w)
foreach(t gta_game gta_rw)
    target_include_directories(${t} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/compat" "${GTA_ROOT}/include" ${GTA_SRC_INCLUDE_DIRS})
    target_link_libraries(${t} PRIVATE librw)  # RW object types are librw objects (port/posix/rw)
    target_compile_options(${t} PRIVATE ${GTA_GAME_FLAGS})
endforeach()

# libjpeg 6b as the game links it (third_party/jpeg-6b/GTA.md): the system libjpeg is another version, and
# jpeg_CreateDecompress rejects a caller built against 6b's struct layout. /J in the original = unsigned char.
file(GLOB GTA_JPEG_SOURCES CONFIGURE_DEPENDS "${GTA_ROOT}/third_party/jpeg-6b/*.c")
add_library(gta_jpeg STATIC ${GTA_JPEG_SOURCES})
target_compile_options(gta_jpeg PRIVATE -funsigned-char -w)

# RenderWare: librw (third_party/librw, see GTA.md there). NULL first (no rendering: loading, frames, clumps,
# plugins); GTA_LIBRW_GL3=ON for the OpenGL 3 backend on SDL3.
option(GTA_LIBRW_GL3 "librw with the GL3 backend (SDL3) instead of NULL" OFF)
file(GLOB GTA_LIBRW_SOURCES CONFIGURE_DEPENDS
    "${GTA_ROOT}/third_party/librw/src/*.cpp" "${GTA_ROOT}/third_party/librw/src/d3d/*.cpp"
    "${GTA_ROOT}/third_party/librw/src/gl/*.cpp" "${GTA_ROOT}/third_party/librw/src/gl/glad/glad.c"
    "${GTA_ROOT}/third_party/librw/src/ps2/*.cpp" "${GTA_ROOT}/third_party/librw/src/lodepng/lodepng.cpp")
add_library(librw STATIC ${GTA_LIBRW_SOURCES})
target_include_directories(librw PUBLIC "${GTA_ROOT}/third_party/librw")
target_compile_definitions(librw PRIVATE LODEPNG_NO_COMPILE_CPP NDEBUG)
set_target_properties(librw PROPERTIES CXX_STANDARD 11 CXX_EXTENSIONS OFF C_STANDARD 11)
target_compile_options(librw PRIVATE -w)
if(GTA_LIBRW_GL3)
    find_package(SDL3 REQUIRED CONFIG)
    find_package(OpenGL REQUIRED)
    target_compile_definitions(librw PUBLIC RW_GL3 LIBRW_SDL3)
    target_link_libraries(librw PUBLIC SDL3::SDL3 PRIVATE OpenGL::GL)
    # the D3D9 device on GL (README.md, "Rendering"), part of RW like rw/
    file(GLOB GTA_PORT_D3D_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/d3d/*.cpp")
    target_sources(gta_rw PRIVATE ${GTA_PORT_D3D_SOURCES})
else()
    target_compile_definitions(librw PUBLIC RW_NULL)
endif()

# The platform layer:the Win32 / DirectX / QuickTime surface of src/ on POSIX and SDL3 (README.md, "Platform layer").
find_package(SDL3 REQUIRED CONFIG)
file(GLOB GTA_PLATFORM_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/platform/*.cpp")
list(REMOVE_ITEM GTA_PLATFORM_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/platform/main.cpp")
add_library(gta_platform STATIC ${GTA_PLATFORM_SOURCES})
target_include_directories(gta_platform PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/compat")
target_compile_options(gta_platform PRIVATE -fms-extensions -include "${CMAKE_CURRENT_SOURCE_DIR}/compat/msvc.h"
    -Wno-microsoft-anon-tag)
target_link_libraries(gta_platform PUBLIC SDL3::SDL3)
# The intro movies (platform/movie.cpp) are decoded with FFmpeg; without it the game skips them.
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(FFMPEG IMPORTED_TARGET libavformat libavcodec libswscale libswresample libavutil)
endif()
if(FFMPEG_FOUND)
    target_compile_definitions(gta_platform PRIVATE GTA_PORT_FFMPEG)
    target_link_libraries(gta_platform PUBLIC PkgConfig::FFMPEG)
endif()

# The game executable. Not built by default until it links: `ninja -C build/macos/cmake gta_sa` lists what is
# still undefined.
find_library(VORBISFILE_LIB vorbisfile REQUIRED)
add_executable(gta_sa EXCLUDE_FROM_ALL "${CMAKE_CURRENT_SOURCE_DIR}/platform/main.cpp")
target_include_directories(gta_sa PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/compat")
target_compile_options(gta_sa PRIVATE -fms-extensions -include "${CMAKE_CURRENT_SOURCE_DIR}/compat/msvc.h")
if(APPLE)
    target_link_libraries(gta_sa PRIVATE -Wl,-all_load gta_game gta_platform gta_jpeg ${VORBISFILE_LIB}
        "-framework CoreFoundation")
else()
    # Linux: every object of the game's archives, as -all_load (the game's static initializers and the symbols
    # nothing else references)
    target_link_libraries(gta_sa PRIVATE -Wl,--whole-archive gta_game gta_platform -Wl,--no-whole-archive gta_jpeg
        ${VORBISFILE_LIB} ${CMAKE_DL_LIBS} pthread)
endif()

# Tests of the port's RenderWare through the game's declarations (rw/, librw): `ninja -C <build> gta_rw_test`,
# run from the game folder. On GL3 it draws a model and writes a screenshot.
# It links the game's render pipelines (src/render/CustomPipelines.cpp, BuildingPipeline.cpp), the pipeline ids of
# src/RenderWare/D3DResourceSystem.cpp, CVector of src/Core/Matrix.cpp and Vector.cpp, the atomic flags of
# src/render/VisibilityPlugins.cpp); the rest of the game is stand-ins
# (tests/game_standins.cpp, from tests/standins.py).
add_executable(gta_rw_test EXCLUDE_FROM_ALL "${CMAKE_CURRENT_SOURCE_DIR}/tests/rw_test.cpp"
    "${GTA_ROOT}/src/render/CustomPipelines.cpp" "${GTA_ROOT}/src/render/BuildingPipeline.cpp"
    "${GTA_ROOT}/src/RenderWare/D3DResourceSystem.cpp"
    "${GTA_ROOT}/src/Core/Matrix.cpp" "${GTA_ROOT}/src/Core/Vector.cpp" "${GTA_ROOT}/src/render/VisibilityPlugins.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/game_standins.cpp"
    $<TARGET_OBJECTS:gta_rw>)
target_include_directories(gta_rw_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/compat" "${GTA_ROOT}/include" ${GTA_SRC_INCLUDE_DIRS})
target_compile_options(gta_rw_test PRIVATE ${GTA_GAME_FLAGS})
target_link_libraries(gta_rw_test PRIVATE librw gta_platform)
if(GTA_LIBRW_GL3)
    target_link_libraries(gta_rw_test PRIVATE OpenGL::GL)
endif()
