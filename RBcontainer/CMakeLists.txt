cmake_minimum_required(VERSION 3.14)
project(RBContainer VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(rbcontainer INTERFACE)

target_include_directories(rbcontainer INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

set(CMAKE_INSTALL_PREFIX "${CMAKE_CURRENT_SOURCE_DIR}/install" CACHE PATH "Install prefix")

install(TARGETS rbcontainer
    EXPORT rbcontainer-targets
)

install(FILES include/core.hpp
    DESTINATION include
)

install(FILES src/core.tpp
    DESTINATION include/src
)

install(EXPORT rbcontainer-targets
    FILE rbcontainer-config.cmake
    DESTINATION lib/cmake/rbcontainer
)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(test_rbcontainer tests/test_rbcontainer.cpp)
target_link_libraries(test_rbcontainer rbcontainer gtest_main)
target_include_directories(test_rbcontainer PRIVATE include)

include(GoogleTest)
gtest_discover_tests(test_rbcontainer)