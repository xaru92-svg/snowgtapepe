
cmake_minimum_required(VERSION 3.21)
project(WinterCore LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "WinterCore ASI must be built on Windows with the x86 toolchain.")
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
  message(FATAL_ERROR "Configure with an x86 (Win32) compiler/toolchain.")
endif()

add_library(WinterCore SHARED
  src/dllmain.cpp
  src/config.cpp
  src/logger.cpp
  src/runtime.cpp
  src/d3d9_probe.cpp
)

target_compile_features(WinterCore PRIVATE cxx_std_17)

target_compile_definitions(WinterCore PRIVATE
  WIN32_LEAN_AND_MEAN
  NOMINMAX
  WINTERCORE_BUILD
)

target_include_directories(WinterCore PRIVATE src)

set_target_properties(WinterCore PROPERTIES
  PREFIX ""
  OUTPUT_NAME "WinterCore"
  SUFFIX ".asi"
)

target_link_libraries(WinterCore PRIVATE)

if(MSVC)
  target_compile_options(WinterCore PRIVATE /W4 /permissive- /EHsc)
endif()
