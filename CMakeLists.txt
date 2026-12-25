# svr2009 - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(svr2009 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)

# Sources
set(SVR2009_SOURCES
    src/main.cpp
    src/any360_graphics.cpp
    src/any360_system.cpp
    src/xdk_natives.cpp
)

if(WIN32)
    add_executable(svr2009 WIN32 ${SVR2009_SOURCES})
else()
    add_executable(svr2009 ${SVR2009_SOURCES})
endif()

rexglue_setup_target(svr2009)

# Any360 (github.com/GaetanVigner/Any360): its layers built from its checkout with this toolchain; the GPU goes
# through them with --any360_gpu=true (src/any360_graphics.cpp), the system calls with --any360_sys_groups=...
# (src/any360_system.cpp).
set(SVR2009_ANY360_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Any360" CACHE PATH "Any360 checkout")
add_subdirectory("${SVR2009_ANY360_DIR}/layer/sys" any360 EXCLUDE_FROM_ALL)
target_link_libraries(svr2009 PRIVATE any360_host_rexglue)
# The C runtime functions Any360 has natives for, found in the generated code by their instructions (Any360's
# tools/xdk_crt.py) and bound at build time; the other XDK library functions and the D3D device layout:
# src/xdk_natives.cpp (with the D3D GPU wait step), d3d_layout.h written at build time from Any360's
# titles/svr2009/d3d_layout.json (any360_d3d_layout).
# ceil 8257E258 and floor 8257E470 too: no run reaches them (0.1.1204 match verify), proven on the title's own code
# (Any360 0.1.1439).
any360_bind_xdk_crt(svr2009 "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")
any360_d3d_layout(svr2009 svr2009 "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")

# -DSVR2009_ASAN=ON: AddressSanitizer over Any360's layers and this glue (not the recompiled title), to catch heap
# corruption where it happens.
option(SVR2009_ASAN "AddressSanitizer over Any360 and the glue" OFF)
if(SVR2009_ASAN)
  foreach(_asan_target svr2009 any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_sys_ppc any360_xenos_shader)
    if(TARGET ${_asan_target})
      target_compile_options(${_asan_target} PRIVATE -fsanitize=address)
      # Mixed with uninstrumented objects (the title, the runtime): no STL container annotations.
      target_compile_definitions(${_asan_target} PRIVATE _DISABLE_STL_ANNOTATION _DISABLE_STRING_ANNOTATION _DISABLE_VECTOR_ANNOTATION)
    endif()
  endforeach()
  # ASan's runtime defines the global operator new / delete: Any360's allocation counter leaves its own out.
  target_compile_definitions(any360_alloc_meter PRIVATE ANY360_ALLOC_METER_NO_OPERATORS)
  target_link_options(svr2009 PRIVATE -fsanitize=address)
endif()

# Line tables for Any360's code and a PDB for the executable (the recompiled title's line tables come from
# REXGLUE_RECOMP_DEBUG_INFO): profiles (any360_gpu_profile) symbolized with llvm-symbolizer.
foreach(_any360_target any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_xenos_shader)
  if(TARGET ${_any360_target})
    # CodeView and the PDB are the Windows (COFF) link's; line tables everywhere.
    target_compile_options(${_any360_target} PRIVATE -gline-tables-only $<$<PLATFORM_ID:Windows>:-gcodeview>)
  endif()
endforeach()
if(WIN32)
  target_link_options(svr2009 PRIVATE "-Wl,/DEBUG")
endif()

# The runtime next to the executable (its RUNPATH is $ORIGIN); build.ps1 does it on Windows.
if(NOT WIN32)
  foreach(_rex_lib rex::runtime rex::gpu-xenos)
    if(TARGET ${_rex_lib})
      add_custom_command(TARGET svr2009 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${_rex_lib}> $<TARGET_FILE_DIR:svr2009>
        VERBATIM)
    endif()
  endforeach()
endif()
