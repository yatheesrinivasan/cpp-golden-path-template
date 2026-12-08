cmake_minimum_required(VERSION 3.25)

# Production code is C only; C++ is enabled just for the unit tests (see below).
project(ringbuf VERSION 0.1.0 DESCRIPTION "Golden Path sample component" LANGUAGES C)

option(RINGBUF_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})
option(RINGBUF_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

add_library(ringbuf STATIC src/ringbuf.c)
add_library(ringbuf::ringbuf ALIAS ringbuf)
target_include_directories(ringbuf PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
target_compile_features(ringbuf PUBLIC c_std_11)
set_target_properties(ringbuf PROPERTIES C_EXTENSIONS OFF)
target_compile_options(ringbuf PRIVATE
  $<$<C_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
  $<$<BOOL:${RINGBUF_WARNINGS_AS_ERRORS}>:-Werror>
)

if(RINGBUF_BUILD_TESTS)
  enable_language(CXX)
  enable_testing()
  add_subdirectory(tests)
endif()
