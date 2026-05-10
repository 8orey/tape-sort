#pragma once

#include "tape/tapes/ITape.hpp"

#include <iostream>

namespace tape {

struct StreamTape : ITape {
  StreamTape(std::iostream &stream) : stream(&stream) { 
      stream.seekg(0, std::ios::end);
      size = stream.tellg();
      rewind();
  }
  virtual ~StreamTape() = default;

  std::int32_t read() override;
  std::streampos carrette() const override;
  void write(std::int32_t value) override;
  void next() override;
  void prev() override;
  void rewind() override;
  bool isEnd() const override;

private:
  std::iostream *stream;
  std::size_t size;
};

} // namespace tape
