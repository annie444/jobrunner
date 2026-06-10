# Parent project does not export its library target, so this CML implicitly
# depends on being added from it, i.e. the testing is done only from the build
# tree and is not feasible from an install location

project(jobrunnerTests LANGUAGES CXX)

# ---- Dependencies ----

find_package(Catch2 REQUIRED)
include(Catch)

# ---- Tests ----

add_executable(jobrunner_test_runner source/test_runner.cpp)
target_link_libraries(
    jobrunner_test_runner PRIVATE
    jobrunner_lib
    Catch2::Catch2WithMain
)
target_compile_features(jobrunner_test_runner PRIVATE cxx_std_20)

catch_discover_tests(jobrunner_test_runner)

add_executable(jobrunner_test_result source/test_result.cpp)
target_link_libraries(
    jobrunner_test_result PRIVATE
    jobrunner_lib
    Catch2::Catch2WithMain
)
target_compile_features(jobrunner_test_result PRIVATE cxx_std_20)

catch_discover_tests(jobrunner_test_result)

# ---- End-of-file commands ----

add_folders(Test)
