cmake_minimum_required(VERSION 3.23)
project(agg LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)

# AGG 2.4 library (static + shared)
add_subdirectory(agg_lib)

# Examples with raylib + imgui (optional, default ON)
option(AGG_BUILD_EXAMPLES "Build AGG demo examples with raylib backend" ON)

if(AGG_BUILD_EXAMPLES)
  list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
  include(fetch_git)
  include(cmake/deps.cmake)
  add_subdirectory(work)
endif()
