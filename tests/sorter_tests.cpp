#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <memory>
#include <vector>

#include "tape/sorters/MergeSorter.hpp"
#include "tape/sorters/ThreadSorter.hpp"
#include "tape/tapes/ITape.hpp"
#include "tape/tapes/LogTape.hpp"

namespace {

class MemoryTape : public tape::ITape {
public:
  MemoryTape() = default;
  explicit MemoryTape(std::vector<std::int32_t> data)
      : data_(std::move(data)) {}

  std::int32_t read() override {
    if (pos_ >= data_.size()) {
      return 0;
    }
    return data_[pos_];
  }

  std::streampos carrette() const override {
    return static_cast<std::streampos>(pos_);
  }

  void write(std::int32_t value) override {
    if (pos_ >= data_.size()) {
      data_.resize(pos_ + 1);
    }
    data_[pos_] = value;
  }

  void next() override { ++pos_; }

  void prev() override {
    if (pos_ > 0) {
      --pos_;
    }
  }

  void rewind() override { pos_ = 0; }

  bool isEnd() const override { return pos_ >= data_.size(); }

  const std::vector<std::int32_t> &data() const { return data_; }

private:
  std::vector<std::int32_t> data_;
  std::size_t pos_ = 0;
};

auto factory(std::filesystem::path path) {
  return std::make_unique<tape::LogTape>(path, std::make_unique<MemoryTape>(),
                                         tape::Logger{std::cout});
};

} // namespace

TEST(MergeSorterTest, SortsMultipleChunks) {
  MemoryTape input({3, 1, 4, 1, 5, 9});
  MemoryTape output;

  auto tmp_dir = std::filesystem::temp_directory_path() / "yadro-tests-merge";
  tape::MergeSorter sorter(2 * sizeof(std::int32_t), tmp_dir);

  sorter.sort(input, output, factory);

  std::vector<std::int32_t> expected{1, 1, 3, 4, 5, 9};
  EXPECT_EQ(output.data(), expected);
}

TEST(ThreadSorterTest, SortsMultipleChunks) {
  MemoryTape input({10, -1, 7, 3, 3, 2});
  MemoryTape output;

  auto tmp_dir = std::filesystem::temp_directory_path() / "yadro-tests-thread";
  tape::ThreadSorter sorter(3 * 2 * sizeof(std::int32_t), tmp_dir);

  sorter.sort(input, output, factory);

  std::vector<std::int32_t> expected{-1, 2, 3, 3, 7, 10};
  EXPECT_EQ(output.data(), expected);
}
