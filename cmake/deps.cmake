set(DEPS_CACHE_DIR  "${CMAKE_SOURCE_DIR}/../dependencies"
    CACHE PATH "Directory for caching dependency tarballs")
set(DEPS_SOURCE_DIR "${CMAKE_BINARY_DIR}/_deps")

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ── raylib ───────────────────────────────────────────────────────────────────
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)

fetch_git(
  NAME     raylib
  GIT_REPO https://github.com/raysan5/raylib.git
  GIT_TAG  5.5
  CACHE_DIR   ${DEPS_CACHE_DIR}
  SOURCE_DIR  ${DEPS_SOURCE_DIR}
)

# ── imgui (docking branch) ──────────────────────────────────────────────────
set(IMGUI_REPO_KEY "imgui-docking")
set(IMGUI_DIR "${DEPS_SOURCE_DIR}/${IMGUI_REPO_KEY}")

if(NOT EXISTS "${IMGUI_DIR}")
  set(IMGUI_TAR "${DEPS_CACHE_DIR}/${IMGUI_REPO_KEY}.tar.bz2")
  if(EXISTS "${IMGUI_TAR}")
    message(STATUS "Extracting ${IMGUI_REPO_KEY} from cache")
    execute_process(COMMAND ${CMAKE_COMMAND} -E tar xjf "${IMGUI_TAR}"
      WORKING_DIRECTORY "${DEPS_SOURCE_DIR}")
  else()
    message(STATUS "Cloning imgui docking branch")
    execute_process(
      COMMAND git clone --branch docking https://github.com/ocornut/imgui.git "${IMGUI_REPO_KEY}"
      WORKING_DIRECTORY "${DEPS_SOURCE_DIR}"
      RESULT_VARIABLE clone_result)
    if(NOT clone_result EQUAL 0)
      message(FATAL_ERROR "Git clone failed for imgui")
    endif()
    file(MAKE_DIRECTORY "${DEPS_CACHE_DIR}")
    execute_process(
      COMMAND ${CMAKE_COMMAND} -E tar cjf "${IMGUI_TAR}" "${IMGUI_REPO_KEY}"
      WORKING_DIRECTORY "${DEPS_SOURCE_DIR}")
  endif()
endif()

# ── rlImGui ─────────────────────────────────────────────────────────────────
set(RLIMGUI_REPO_KEY "rlImGui")
set(RLIMGUI_DIR "${DEPS_SOURCE_DIR}/${RLIMGUI_REPO_KEY}")

if(NOT EXISTS "${RLIMGUI_DIR}")
  set(RLIMGUI_TAR "${DEPS_CACHE_DIR}/${RLIMGUI_REPO_KEY}.tar.bz2")
  if(EXISTS "${RLIMGUI_TAR}")
    message(STATUS "Extracting ${RLIMGUI_REPO_KEY} from cache")
    execute_process(COMMAND ${CMAKE_COMMAND} -E tar xjf "${RLIMGUI_TAR}"
      WORKING_DIRECTORY "${DEPS_SOURCE_DIR}")
  else()
    message(STATUS "Cloning rlImGui")
    execute_process(
      COMMAND git clone https://github.com/raylib-extras/rlImGui.git "${RLIMGUI_REPO_KEY}"
      WORKING_DIRECTORY "${DEPS_SOURCE_DIR}"
      RESULT_VARIABLE clone_result)
    if(NOT clone_result EQUAL 0)
      message(FATAL_ERROR "Git clone failed for rlImGui")
    endif()
    file(MAKE_DIRECTORY "${DEPS_CACHE_DIR}")
    execute_process(
      COMMAND ${CMAKE_COMMAND} -E tar cjf "${RLIMGUI_TAR}" "${RLIMGUI_REPO_KEY}"
      WORKING_DIRECTORY "${DEPS_SOURCE_DIR}")
  endif()
endif()

# ── imgui library target ────────────────────────────────────────────────────
add_library(imgui STATIC
  ${IMGUI_DIR}/imgui.cpp
  ${IMGUI_DIR}/imgui_draw.cpp
  ${IMGUI_DIR}/imgui_tables.cpp
  ${IMGUI_DIR}/imgui_widgets.cpp
  ${IMGUI_DIR}/imgui_demo.cpp
  ${RLIMGUI_DIR}/rlImGui.cpp
)
target_include_directories(imgui PUBLIC
  ${IMGUI_DIR}
  ${RLIMGUI_DIR}
)
target_link_libraries(imgui PUBLIC raylib)
