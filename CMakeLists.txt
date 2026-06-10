cmake_minimum_required(VERSION 3.14)

include(cmake/prelude.cmake)

project(
    jobrunner
    VERSION 0.1.0
    DESCRIPTION "A basic shell job runner"
    HOMEPAGE_URL "https://github.com/annie444/jobrunner"
    LANGUAGES CXX
)

include(cmake/project-is-top-level.cmake)
include(cmake/variables.cmake)

# ---- Declare library ----

add_library(
    jobrunner_lib OBJECT
    source/runner.cpp
    source/shell_job.cpp
    source/sleep_job.cpp
    source/temp_file.cpp
    source/composite_job.cpp
)

target_include_directories(
    jobrunner_lib ${warning_guard}
    PUBLIC
    "\$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source>"
)

target_compile_features(jobrunner_lib PUBLIC cxx_std_20)

# ---- Declare executable ----

add_executable(jobrunner_exe source/main.cpp)
add_executable(jobrunner::exe ALIAS jobrunner_exe)

set_property(TARGET jobrunner_exe PROPERTY OUTPUT_NAME jobrunner)

target_compile_features(jobrunner_exe PRIVATE cxx_std_20)

target_link_libraries(jobrunner_exe PRIVATE jobrunner_lib)

# ---- Install rules ----

if(NOT CMAKE_SKIP_INSTALL_RULES)
    include(cmake/install-rules.cmake)
endif()

# ---- Developer mode ----

if(NOT jobrunner_DEVELOPER_MODE)
    return()
elseif(NOT PROJECT_IS_TOP_LEVEL)
    message(
      AUTHOR_WARNING
      "Developer mode is intended for developers of jobrunner"
  )
endif()

include(cmake/dev-mode.cmake)
