#pragma once

#include <cstdint>
#include <ios>

namespace tape {

class ITape {
public:
  virtual ~ITape() = default;

  virtual std::int32_t read() = 0;
  virtual std::streampos carrette() const = 0;
  virtual void write(std::int32_t value) = 0;
  virtual void next() = 0;
  virtual void prev() = 0;
  virtual void rewind() = 0;
  virtual bool isEnd() const = 0;
};

} // namespace tape
