cmake_minimum_required(VERSION 4.3)
project(CountInstructions)

find_package(LLVM REQUIRED CONFIG)
list(APPEND CMAKE_MODULE_PATH "${LLVM_CMAKE_DIR}")
include(AddLLVM)

add_definitions(${LLVM_DEFINITIONS})
include_directories(${LLVM_INCLUDE_DIRS})

add_llvm_pass_plugin(CountInstructions CountInstructions.cpp)

#add_library(CountInstructions SHARED CountInstructions.cpp)

#target_link_libraries(CountInstructions LLVM)
