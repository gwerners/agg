function(fetch_git)
  cmake_parse_arguments(
    ARG
    "WITH_SUBMODULES"
    ""
    "NAME;GIT_REPO;GIT_TAG;CACHE_DIR;SOURCE_DIR"
    ${ARGN}
  )

  foreach(var NAME GIT_REPO GIT_TAG CACHE_DIR SOURCE_DIR)
    if(NOT ARG_${var})
      message(FATAL_ERROR "fetch_git: missing required argument: ${var}")
    endif()
  endforeach()

  set(REPO_KEY "${ARG_NAME}-${ARG_GIT_TAG}")
  set(TARBALL_PATH "${ARG_CACHE_DIR}/${REPO_KEY}.tar.bz2")
  set(REPO_DIR "${ARG_SOURCE_DIR}/${REPO_KEY}")

  file(MAKE_DIRECTORY "${ARG_SOURCE_DIR}")

  if(NOT EXISTS "${ARG_CACHE_DIR}")
    if(NOT ALLOW_CREATE_CACHE_DIR)
      message(WARNING 
      "CACHE_DIR does not exist and ALLOW_CREATE_CACHE_DIR is OFF. To enable automatic creation, add:\n" 
      "option(ALLOW_CREATE_CACHE_DIR \"Allow automatic creation of the global cache directory\" ON)")
      message(FATAL_ERROR "aborting due to missing CACHE_DIR.")
    endif()
    message(STATUS "Creating global cache directory: ${ARG_CACHE_DIR}")
    file(MAKE_DIRECTORY "${ARG_CACHE_DIR}")
  endif()

  # If unpacked directory doesn't exist but tarball does, try to extract it
  if(NOT EXISTS "${REPO_DIR}" AND EXISTS "${TARBALL_PATH}")
    message(STATUS "Extracting ${REPO_KEY} from tarball")

    # Try to extract; if fails, re-fetch
    execute_process(
      COMMAND ${CMAKE_COMMAND} -E tar xjf "${TARBALL_PATH}"
      WORKING_DIRECTORY "${ARG_SOURCE_DIR}"
      RESULT_VARIABLE tar_result
    )

    if(NOT tar_result EQUAL 0)
      message(WARNING "Tarball for ${REPO_KEY} is corrupted. Re-downloading repository.")
      file(REMOVE "${TARBALL_PATH}")
    endif()
  endif()

  # Clone repository if necessary
  if(NOT EXISTS "${REPO_DIR}")
    message(STATUS "Cloning ${REPO_KEY} from ${ARG_GIT_REPO}")

    set(clone_cmd git clone --branch ${ARG_GIT_TAG} ${ARG_GIT_REPO} "${REPO_KEY}")
    if(ARG_WITH_SUBMODULES)
      set(clone_cmd git clone --recursive --branch ${ARG_GIT_TAG} ${ARG_GIT_REPO} "${REPO_KEY}")
    endif()

    execute_process(
      COMMAND ${clone_cmd}
      WORKING_DIRECTORY "${ARG_SOURCE_DIR}"
      RESULT_VARIABLE clone_result
    )
    if(NOT clone_result EQUAL 0)
      message(FATAL_ERROR "Git clone failed for ${REPO_KEY}")
    endif()

    # Create tarball
    message(STATUS "Compressing ${REPO_KEY} into cache")
    execute_process(
      COMMAND ${CMAKE_COMMAND} -E tar cjf "${TARBALL_PATH}" "${REPO_KEY}"
      WORKING_DIRECTORY "${ARG_SOURCE_DIR}"
    )
  endif()

  # Use FetchContent to include the unpacked source
  include(FetchContent)
  FetchContent_Declare(
    ${ARG_NAME}
    SOURCE_DIR "${REPO_DIR}"
  )
  FetchContent_MakeAvailable(${ARG_NAME})
endfunction()

function(fetch_git_clean)
  cmake_parse_arguments(
    ARG
    "CLEAN_CACHE"
    ""
    "NAME;GIT_TAG;CACHE_DIR;SOURCE_DIR"
    ${ARGN}
  )

  foreach(var NAME GIT_TAG CACHE_DIR SOURCE_DIR)
    if(NOT ARG_${var})
      message(FATAL_ERROR "fetch_git_clean: missing required argument: ${var}")
    endif()
  endforeach()

  set(REPO_KEY "${ARG_NAME}-${ARG_GIT_TAG}")
  set(REPO_DIR "${ARG_SOURCE_DIR}/${REPO_KEY}")
  set(TARBALL_PATH "${ARG_CACHE_DIR}/${REPO_KEY}.tar.bz2")

  if(EXISTS "${REPO_DIR}")
    message(STATUS "Removing source directory: ${REPO_DIR}")
    file(REMOVE_RECURSE "${REPO_DIR}")
  else()
    message(STATUS "Source directory not found: ${REPO_DIR}")
  endif()

  if(ARG_CLEAN_CACHE)
    if(EXISTS "${TARBALL_PATH}")
      message(STATUS "Removing cache tarball: ${TARBALL_PATH}")
      file(REMOVE "${TARBALL_PATH}")
    else()
      message(STATUS "Cache tarball not found: ${TARBALL_PATH}")
    endif()
  endif()
endfunction()
