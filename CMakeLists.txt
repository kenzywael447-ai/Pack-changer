cmake_minimum_required(VERSION 3.22)
project(packswitcher C CXX ASM)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(dobby
  GIT_REPOSITORY https://github.com/jmpews/Dobby.git
    GIT_TAG 5dfc854)
set(DOBBY_DEBUG OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(dobby)

add_library(packswitcher SHARED packswitcher.cpp)
target_include_directories(packswitcher PRIVATE ${dobby_SOURCE_DIR}/include)
target_link_libraries(packswitcher dobby_static log)
