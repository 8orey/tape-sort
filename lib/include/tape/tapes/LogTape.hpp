#pragma once

#include "tape/Logger.hpp"
#include "tape/tapes/ITape.hpp"

#include <cstdint>
#include <string>

namespace tape {

struct Statistics {
  std::size_t read = 0;
  std::size_t write = 0;
  std::size_t next = 0;
  std::size_t prev = 0;
  std::size_t rewind = 0;
};

struct LogTape : ITape {
  LogTape(std::string name, std::unique_ptr<ITape> inner_tape, Logger logger)
      : name(name), inner_tape(std::move(inner_tape)),
        logger(std::move(logger)) {}
  virtual ~LogTape() = default;

  std::int32_t read() override;
  std::streampos carrette() const override;
  void write(std::int32_t value) override;
  void next() override;
  void prev() override;
  void rewind() override;
  bool isEnd() const override;

  Statistics get_statistics() const;

private:
  void pretty_log(std::string_view descr) const;

  std::string name;
  std::unique_ptr<ITape> inner_tape;
  Logger logger;
  Statistics statistics;
};

} // namespace tape
