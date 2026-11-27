cmake_minimum_required(VERSION 3.15)
project(learn_modern_opengl_c C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

find_package(glfw3 3.3 REQUIRED)

add_library(glad STATIC lib/glad/glad.c)
add_library(shader STATIC lib/shader/shader.c)
add_library(stb STATIC lib/stb/stb_image.c)

target_include_directories(stb PUBLIC lib)
target_include_directories(glad PUBLIC lib)
target_include_directories(shader PUBLIC lib)

file(GLOB EXERCISE_SOURCES CONFIGURE_DEPENDS
     ${CMAKE_SOURCE_DIR}/src/*/exercise_*.c)

foreach(source IN LISTS EXERCISE_SOURCES)
  get_filename_component(exercise ${source} NAME_WE)
  get_filename_component(chapter_dir ${source} DIRECTORY)
  get_filename_component(chapter ${chapter_dir} NAME)

  set(target "${chapter}_${exercise}")

  add_executable(${target} ${source})
  target_link_libraries(${target} PRIVATE glad glfw shader stb ${CMAKE_DL_LIBS} m)

  target_compile_definitions(${target} PRIVATE PROJECT_ROOT="${CMAKE_SOURCE_DIR}")

  set_target_properties(${target} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    C_STANDARD 11
  )

  target_compile_options(${target} PRIVATE -Wall -Wextra)
endforeach()