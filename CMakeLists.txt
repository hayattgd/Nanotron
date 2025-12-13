cmake_minimum_required(VERSION 3.16)
project(Nanotron VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(
  NANOTRON_SRC
  src/main.cc
  src/application.cc
  src/chip.cc
  src/render/openglrender.cc
  src/file.cc
  src/filesystem/vfs.cc
)

add_subdirectory(thirdparty/glad)
add_subdirectory(thirdparty/glfw)
add_subdirectory(thirdparty/glm)
include(cmake/lua.cmake)

add_executable(Nanotron ${NANOTRON_SRC})
target_include_directories(Nanotron PUBLIC include)
target_link_libraries(Nanotron PUBLIC glad glfw glm lua)

add_custom_command(
  TARGET
  Nanotron
  PRE_BUILD
  COMMAND
  ${CMAKE_COMMAND}
  -E
  copy_directory
  ${CMAKE_SOURCE_DIR}/res
  ${CMAKE_BINARY_DIR}/res
)
