#pragma once

#include "tape/TapeConfig.hpp"
#include "tape/tapes/ITape.hpp"

namespace tape {

struct DelayedTape : ITape {
  DelayedTape(std::unique_ptr<ITape> inner_tape, TapeConfig config)
      : inner_tape(std::move(inner_tape)), config(std::move(config)) {}
  virtual ~DelayedTape() = default;

  std::int32_t read() override;
  std::streampos carrette() const override;
  void write(std::int32_t value) override;
  void next() override;
  void prev() override;
  void rewind() override;
  bool isEnd() const override;

private:
  std::unique_ptr<ITape> inner_tape;
  TapeConfig config;
};

} // namespace tape
