cmake_minimum_required(VERSION 3.16)
project(AirportTurnaround CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB APP_SOURCES src/*.cpp)
list(REMOVE_ITEM APP_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

add_library(airport_core STATIC ${APP_SOURCES})
target_include_directories(airport_core PUBLIC include)

add_executable(airport src/main.cpp)
target_link_libraries(airport airport_core)

add_executable(run_tests tests/test_main.cpp)
target_link_libraries(run_tests airport_core)

add_executable(heap_trace tests/heap_trace.cpp)
target_link_libraries(heap_trace airport_core)

if(MSVC)
  target_compile_options(airport_core PRIVATE /W4)
else()
  target_compile_options(airport_core PRIVATE -Wall -Wextra -pedantic)
endif()
