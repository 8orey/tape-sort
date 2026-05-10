#include <gtest/gtest.h>
#include <rapidcheck/gtest.h>

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <vector>

#include "tape/sorters/MergeSorter.hpp"
#include "tape/sorters/ThreadSorter.hpp"
#include "tape/tapes/ITape.hpp"

#include "MemoryTape.hpp"

namespace {

std::vector<std::int32_t> sorted_copy(std::vector<std::int32_t> v) {
  std::sort(v.begin(), v.end());
  return v;
}

} // namespace

RC_GTEST_PROP(MergeSorterProperty, SortsLikeStdSort, ()) {
  const auto input_vec = *rc::gen::container<std::vector<std::int32_t>>(
      rc::gen::inRange<std::int32_t>(-1000, 1000));

  MemoryTape input(input_vec);
  MemoryTape output;

  auto tmp_dir = std::filesystem::temp_directory_path() / "yadro-rc-merge";
  tape::MergeSorter sorter(4 * sizeof(std::int32_t), tmp_dir);

  tape::FileTapeFactory factory = [](std::filesystem::path) {
    return std::make_unique<MemoryTape>();
  };

  sorter.sort(input, output, std::move(factory));

  RC_ASSERT(output.data() == sorted_copy(input_vec));
}

RC_GTEST_PROP(ThreadSorterProperty, SortsLikeStdSort, ()) {
  const auto input_vec = *rc::gen::container<std::vector<std::int32_t>>(
      rc::gen::inRange<std::int32_t>(-1000, 1000));

  MemoryTape input(input_vec);
  MemoryTape output;

  auto tmp_dir = std::filesystem::temp_directory_path() / "yadro-rc-thread";
  tape::ThreadSorter sorter(3 * 4 * sizeof(std::int32_t), tmp_dir);

  tape::FileTapeFactory factory = [](std::filesystem::path) {
    return std::make_unique<MemoryTape>();
  };

  sorter.sort(input, output, std::move(factory));

  RC_ASSERT(output.data() == sorted_copy(input_vec));
}
