add_library(yadro-tape-lib STATIC)

set(yadro-tape-lib-sources
  src/Logger.cpp
  src/TapeConfig.cpp

  src/tapes/DelayedTape.cpp
  src/tapes/LogTape.cpp
  src/tapes/StreamTape.cpp

  src/sorters/SorterBase.cpp
  src/sorters/MergeSorter.cpp
  src/sorters/ThreadSorter.cpp
)

target_sources(yadro-tape-lib PRIVATE ${yadro-tape-lib-sources})
target_include_directories(yadro-tape-lib PUBLIC include)
target_include_directories(yadro-tape-lib PRIVATE private)
