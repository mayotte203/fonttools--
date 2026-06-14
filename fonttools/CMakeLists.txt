cmake_minimum_required(VERSION 3.5)
include(CMakePrintHelpers)

project(fonttools LANGUAGES CXX)

SET( fonttools_src
  fonttools.cpp
  font.cpp
  stb.cpp
  converter.cpp
)
SOURCE_GROUP(fonttools FILES ${fonttools_src})

add_executable(fonttools ${fonttools_src})

target_compile_features(fonttools PRIVATE cxx_std_20)
target_link_libraries(fonttools glfw glad glm stb imgui assimp)