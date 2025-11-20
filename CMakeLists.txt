cmake_minimum_required(VERSION 3.15)
project(ExpatDemo LANGUAGES CXX)

find_package(EXPAT REQUIRED)

add_executable(expat_demo main.cpp)

target_link_libraries(expat_demo PRIVATE EXPAT::EXPAT)

set_target_properties(expat_demo PROPERTIES RUNTIME_OUTPUT_DIRECTORY
                                            ${CMAKE_BINARY_DIR}/bin)
