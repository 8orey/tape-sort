#pragma once

#include "tape/tapes/ITape.hpp"

#include <cstdint>
#include <vector>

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
