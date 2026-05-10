include(FetchContent)
include(GoogleTest)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)

FetchContent_Declare(
  rapidcheck
  GIT_REPOSITORY https://github.com/emil-e/rapidcheck.git
  GIT_TAG master
)

FetchContent_MakeAvailable(googletest)
FetchContent_MakeAvailable(rapidcheck)

add_executable(yadro-tape-tests
  main.cpp
  tape_tests.cpp
  sorter_tests.cpp
  property_tests.cpp
  perf_tests.cpp
)

target_link_libraries(yadro-tape-tests
  PRIVATE yadro-tape-lib gtest gmock rapidcheck
)

target_compile_definitions(yadro-tape-tests
  PRIVATE YADRO_TESTS_DIR=\"${CMAKE_CURRENT_LIST_DIR}\"
)

target_include_directories(yadro-tape-tests
  PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${rapidcheck_SOURCE_DIR}/include
    ${rapidcheck_SOURCE_DIR}/extras/gtest/include
)

gtest_discover_tests(yadro-tape-tests)
