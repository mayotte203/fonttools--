cmake_minimum_required(VERSION 3.5)

include(ExternalProject)
include(FetchContent)

FetchContent_Declare(
  glfw
  GIT_REPOSITORY "https://github.com/glfw/glfw.git"
  GIT_TAG master
)
FetchContent_MakeAvailable(glfw)
FetchContent_Declare(
  glad
  GIT_REPOSITORY "https://github.com/Dav1dde/glad.git"
  GIT_TAG master
)
FetchContent_MakeAvailable(glad)
FetchContent_Declare(
  glm
  GIT_REPOSITORY "https://github.com/g-truc/glm.git"
  GIT_TAG master
)
FetchContent_MakeAvailable(glm)
FetchContent_Declare(
  stb
  GIT_REPOSITORY "https://github.com/nothings/stb.git"
  GIT_TAG master
  SOURCE_DIR ${FETCHCONTENT_BASE_DIR}/stb-src/stb
  BINARY_DIR ${FETCHCONTENT_BASE_DIR}/stb-build/stb
)
FetchContent_MakeAvailable(stb)
FetchContent_Declare(
  imgui
  GIT_REPOSITORY "https://github.com/ocornut/imgui.git"
  GIT_TAG master
  SOURCE_DIR ${FETCHCONTENT_BASE_DIR}/imgui-src/imgui
  BINARY_DIR ${FETCHCONTENT_BASE_DIR}/imgui-build/imgui
)
FetchContent_MakeAvailable(imgui)
FetchContent_Declare(
  assimp
  GIT_REPOSITORY "https://github.com/assimp/assimp.git"
  GIT_TAG master
)
FetchContent_MakeAvailable(assimp)
FetchContent_Declare(
  entt
  GIT_REPOSITORY "https://github.com/skypjack/entt.git"
  GIT_TAG main
  SOURCE_SUBDIR src/entt
)
FetchContent_MakeAvailable(entt)

add_library(stb INTERFACE)
target_include_directories(stb INTERFACE ${stb_SOURCE_DIR}/..)

# TODO: redo
file(GLOB IMGUI_SOURCES ${imgui_SOURCE_DIR}/*.cpp 
                        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp 
                        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)
add_library(imgui STATIC ${IMGUI_SOURCES})
target_link_libraries(imgui glfw)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})     #  #include "imgui.h" for library itself
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR}/..)  #  #inlude <imgui/imgui.h> for client

#add_library(entt INTERFACE)
#target_include_directories(entt INTERFACE ${entt_SOURCE_DIR}/src/entt/..)