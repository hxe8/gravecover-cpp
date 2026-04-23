cmake_minimum_required(VERSION 3.20)
project(gravecover LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (MSVC)
  add_compile_options(/W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -O2)
endif()

add_library(gravecover_core
    src/cover/dlx.cpp
    src/problem/latin_square.cpp
)

target_include_directories(gravecover_core PUBLIC src)

add_executable(gravecover
    src/main.cpp
)

target_link_libraries(gravecover PRIVATE gravecover_core)

enable_testing()

add_executable(gravecover_tests
    tests/smoke.cpp
)

target_link_libraries(gravecover_tests PRIVATE gravecover_core)

add_test(NAME gravecover_smoke COMMAND gravecover_tests)
