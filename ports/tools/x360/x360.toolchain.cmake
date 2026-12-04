# The Xbox 360 (RXDK-360's clang, powerpc64-unknown-xbox360; see VITA.md's sibling X360.md): CMake builds the game and
# the port's layers into the little-endian world (tools/x360/cc_le.py runs each C file through leswap.py), and
# tools/x360/build.py links them with the native platform layer (port/x360/msbuild) into default.xex.
#
#   cmake -G Ninja -B build-x360 -DCMAKE_TOOLCHAIN_FILE=tools/x360/x360.toolchain.cmake     (build.py does this)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ppc64)
set(XBOX360 1)

if(DEFINED ENV{RXDK360})
    file(TO_CMAKE_PATH "$ENV{RXDK360}" RXDK360)
else()
    set(RXDK360 "E:/RXDK-360")
endif()
set(RXDK360 "${RXDK360}" CACHE PATH "RXDK-360's folder")
set(X360_TOOLS "${CMAKE_CURRENT_LIST_DIR}")
set(X360_CLANG_BIN "${RXDK360}/bin/clang/bin")

set(CMAKE_C_COMPILER "${X360_CLANG_BIN}/clang.exe")
set(CMAKE_C_COMPILER_TARGET powerpc64-unknown-xbox360)
set(CMAKE_ASM_COMPILER "${X360_CLANG_BIN}/clang.exe")
set(CMAKE_AR "${X360_CLANG_BIN}/llvm-ar.exe" CACHE FILEPATH "")
set(CMAKE_RANLIB "" CACHE FILEPATH "")
set(CMAKE_NM "${X360_TOOLS}/nm.cmd" CACHE FILEPATH "")
set(CMAKE_OBJCOPY "${X360_TOOLS}/objcopy.cmd" CACHE FILEPATH "")
set(X360_LLD "${X360_CLANG_BIN}/ld.lld.exe")

# each C file through IR, leswap.py and back (CMake's own look at the compiler runs clang alone)
find_program(X360_PY NAMES py)
if(X360_PY)
    set(CMAKE_C_COMPILER_LAUNCHER "${X360_PY};-3;${X360_TOOLS}/cc_le.py")
else()
    find_program(X360_PYTHON NAMES python3 python REQUIRED)
    set(CMAKE_C_COMPILER_LAUNCHER "${X360_PYTHON};${X360_TOOLS}/cc_le.py")
endif()
# the relocatable links (a program's objects, the host's layers): ld.lld through the same script
set(CVS2_RELOC_LINKER ${CMAKE_C_COMPILER_LAUNCHER} "${CMAKE_C_COMPILER}")

# picolibc, as RXDK-360's MSBuild toolset compiles C
set(X360_INC "${RXDK360}/bin/clang/include")
set(CMAKE_C_FLAGS_INIT
    "-fshort-wchar -D__Picolibc__ -D_GNU_SOURCE -D__XBOX360__ -I${X360_INC}/config -I${X360_INC}/picolibc -include picolibc.h")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_C_COMPILER_WORKS 1)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
