cmake_minimum_required(VERSION 3.15)
project(normalize_bench C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include(CheckCCompilerFlag)

option(USE_SSE2 "Enable SSE2 optimizations" OFF)
option(USE_AVX2 "Enable AVX2 optimizations" OFF)
option(USE_NEON "Enable NEON optimizations" OFF)

# Common optimization flags
add_compile_options(-O3 -ffast-math -fno-math-errno)

# x86 SSE2
if(USE_SSE2)
  check_c_compiler_flag("-msse2" CC_HAS_SSE2)
  if(CC_HAS_SSE2)
    add_compile_options(-msse2)
    add_compile_definitions(USE_SSE2)
  endif()
endif()

# x86 AVX2
if(USE_AVX2)
  check_c_compiler_flag("-mavx2" CC_HAS_AVX2)
  if(CC_HAS_AVX2)
    add_compile_options(-mavx2)
    add_compile_definitions(USE_AVX2)
  endif()
endif()

# ARM NEON (aarch64 usually has NEON by default; try common flags for portability)
if(USE_NEON)
  check_c_compiler_flag("-march=armv8-a+simd" CC_HAS_ARMV8_SIMD)
  check_c_compiler_flag("-mfpu=neon" CC_HAS_MFPU_NEON)
  if(CC_HAS_ARMV8_SIMD)
    add_compile_options(-march=armv8-a+simd)
  elseif(CC_HAS_MFPU_NEON)
    add_compile_options(-mfpu=neon)
  endif()
  add_compile_definitions(USE_NEON)
endif()

# Minimal bench target for now (will be expanded as implementations land)
set(BENCH_SOURCES
  bench/bench_normalize.c
  src/normalize_scalar.c
  src/io_csv.c
  src/normalize_quake.c
  src/dispatch.c
)

if(USE_SSE2)
  list(APPEND BENCH_SOURCES src/normalize_sse.c)
endif()

if(USE_AVX2)
  list(APPEND BENCH_SOURCES src/normalize_avx.c)
endif()

if(USE_NEON)
  list(APPEND BENCH_SOURCES src/normalize_neon.c)
else()
  # normalize_neon.c compila sem NEON (fallback), mas podemos omitir em plataformas x86
endif()

add_executable(bench_normalize ${BENCH_SOURCES})

# Link libm when available
include(CheckLibraryExists)
check_library_exists(m cos "" HAVE_LIBM)
if(HAVE_LIBM)
  target_link_libraries(bench_normalize PRIVATE m)
endif()

if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
  target_compile_options(bench_normalize PRIVATE -Wall -Wextra -Wno-unused-parameter -Wno-unused-variable)
endif()

target_include_directories(bench_normalize PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)


