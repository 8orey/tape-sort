#include <gtest/gtest.h>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <tuple>
#include <vector>

#include "tape/Logger.hpp"
#include "tape/sorters/MergeSorter.hpp"
#include "tape/sorters/ThreadSorter.hpp"
#include "tape/tapes/FileTape.hpp"

namespace {

static tape::Logger logger{std::cout};

std::vector<std::int32_t> make_random(std::size_t n) {
  std::mt19937 rng(42);
  std::uniform_int_distribution<std::int32_t> dist(-100000, 100000);
  std::vector<std::int32_t> v;
  v.reserve(n);
  for (std::size_t i = 0; i < n; ++i) {
    v.push_back(dist(rng));
  }
  return v;
}

void write_input_file(const std::filesystem::path &path,
                      const std::vector<std::int32_t> &data) {
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  for (auto v : data) {
    out.write(reinterpret_cast<const char *>(&v), sizeof(v));
  }
}

void create_empty_file(const std::filesystem::path &path) {
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
}

bool is_sorted_tape_non_decreasing(tape::FileTape &tape) {
  tape.rewind();

  std::int32_t prev = 0;
  bool has_prev = false;

  for (; !tape.isEnd();) {
    auto value = tape.read();
    if (has_prev && value < prev) {
      return false;
    }
    prev = value;
    has_prev = true;
    tape.next();
  }

  return true;
}

using PerfParams = std::tuple<std::size_t, std::size_t>;

class MergePerfTest : public ::testing::TestWithParam<PerfParams> {};
class ThreadPerfTest : public ::testing::TestWithParam<PerfParams> {};

} // namespace

TEST_P(MergePerfTest, SmokeFile) {
  const auto [elements, block_size] = GetParam();

  auto dir = std::filesystem::temp_directory_path() / "yadro-perf-merge";
  std::filesystem::remove_all(dir);
  std::filesystem::create_directories(dir);

  auto input_path = dir / "input.bin";
  auto output_path = dir / "output.bin";

  auto data = make_random(elements);
  write_input_file(input_path, data);
  create_empty_file(output_path);

  auto tmp_dir = dir / "tmp";
  tape::MergeSorter sorter(block_size * sizeof(std::int32_t), tmp_dir);

  tape::FileTape input_tape(input_path, false);
  tape::FileTape output_tape(output_path, false);

  tape::FileTapeFactory factory = [](std::filesystem::path path) {
    create_empty_file(path);
    return std::make_unique<tape::FileTape>(path, true);
  };

  auto start = std::chrono::steady_clock::now();
  sorter.sort(input_tape, output_tape, std::move(factory));
  auto end = std::chrono::steady_clock::now();

  auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
  logger.println("[Perf] MergeSorter (file) elements={} block={} took {} ms",
                 elements, block_size, ms.count());

  EXPECT_TRUE(is_sorted_tape_non_decreasing(output_tape));
}

TEST_P(ThreadPerfTest, SmokeFile) {
  const auto [elements, block_size] = GetParam();

  auto dir = std::filesystem::temp_directory_path() / "yadro-perf-thread";
  std::filesystem::remove_all(dir);
  std::filesystem::create_directories(dir);

  auto input_path = dir / "input.bin";
  auto output_path = dir / "output.bin";

  auto data = make_random(elements);
  write_input_file(input_path, data);
  create_empty_file(output_path);

  auto tmp_dir = dir / "tmp";
  tape::ThreadSorter sorter(block_size * sizeof(std::int32_t), tmp_dir);

  tape::FileTape input_tape(input_path, false);
  tape::FileTape output_tape(output_path, false);

  tape::FileTapeFactory factory = [](std::filesystem::path path) {
    create_empty_file(path);
    return std::make_unique<tape::FileTape>(path, true);
  };

  auto start = std::chrono::steady_clock::now();
  sorter.sort(input_tape, output_tape, std::move(factory));
  auto end = std::chrono::steady_clock::now();

  auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
  logger.println("[Perf] ThreadSorter (file) elements={} block={} took {} ms",
                 elements, block_size, ms.count());

  EXPECT_TRUE(is_sorted_tape_non_decreasing(output_tape));
}

INSTANTIATE_TEST_SUITE_P(PerfMatrix, MergePerfTest,
                         ::testing::Values(PerfParams{100'000, 256},
                                           PerfParams{100'000, 1024},
                                           PerfParams{1'000'000, 1024},
                                           PerfParams{1'000'000, 4096}));

INSTANTIATE_TEST_SUITE_P(PerfMatrix, ThreadPerfTest,
                         ::testing::Values(PerfParams{100'000, 256},
                                           PerfParams{100'000, 1024},
                                           PerfParams{1'000'000, 1024},
                                           PerfParams{1'000'000, 4096}));
