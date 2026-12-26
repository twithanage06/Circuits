cmake_minimum_required(VERSION 3.20)
project(Circuits CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(CAIRO REQUIRED IMPORTED_TARGET cairo)

add_executable(circuits main.cpp components.cpp)
add_executable(tests tests.cpp components.cpp)
add_executable(vis visualise.cpp)

target_link_libraries(circuits PRIVATE PkgConfig::CAIRO)
target_link_libraries(tests PRIVATE PkgConfig::CAIRO)
target_link_libraries(vis PRIVATE PkgConfig::CAIRO)