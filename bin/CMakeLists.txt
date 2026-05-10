add_executable(yadro-tape-main)

target_sources(yadro-tape-main PRIVATE main.cpp)

target_link_libraries(yadro-tape-main PRIVATE yadro-tape-lib)

set_target_properties(yadro-tape-main PROPERTIES OUTPUT_NAME "yadro-tape")
