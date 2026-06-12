cmake_minimum_required(VERSION 3.10)
project(CacheSimulator CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Force the executable to be placed in the source root directory,
# matching the python script expectations.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

add_executable(sim
    src/main.cpp
    src/cache.cpp
    src/cache.h
    src/set.cpp
    src/set.h
)
