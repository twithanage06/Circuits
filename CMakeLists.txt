cmake_minimum_required(VERSION 3.20)
project(Circuits CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(CAIRO REQUIRED IMPORTED_TARGET cairo)

include_directories(include)

add_executable(circuits examples/main.cpp src/components.cpp src/visualise.cpp)
add_executable(tests tests.cpp src/components.cpp src/visualise.cpp)


target_link_libraries(circuits PRIVATE PkgConfig::CAIRO)
target_link_libraries(tests PRIVATE PkgConfig::CAIRO)
