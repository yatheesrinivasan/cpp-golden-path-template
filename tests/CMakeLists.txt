include(FetchContent)

# Use the GoogleTest installed in the toolchain image (no download, works offline);
# otherwise download this exact version, verified by SHA256.
FetchContent_Declare(
  googletest
  URL      https://github.com/google/googletest/releases/download/v1.17.0/googletest-1.17.0.tar.gz
  URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  FIND_PACKAGE_ARGS NAMES GTest
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(ringbuf_tests test_ringbuf.cpp)
target_link_libraries(ringbuf_tests PRIVATE ringbuf::ringbuf GTest::gtest_main)
target_compile_features(ringbuf_tests PRIVATE cxx_std_17)

include(GoogleTest)
# PRE_TEST discovery: listing happens when ctest runs, which also works for
# cross-compiled binaries executed through an emulator/simulator later.
gtest_discover_tests(ringbuf_tests DISCOVERY_MODE PRE_TEST)
