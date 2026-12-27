cmake_minimum_required(VERSION 3.22)
project(packswitcher CXX)
set(CMAKE_CXX_STANDARD 17)

add_library(dobby UNKNOWN IMPORTED)
set_target_properties(dobby PROPERTIES IMPORTED_LOCATION ${DOBBY_LIB} IMPORTED_NO_SONAME TRUE)

add_library(packswitcher SHARED packswitcher.cpp)
target_include_directories(packswitcher PRIVATE ${DOBBY_INC})
target_link_libraries(packswitcher dobby log)
