#pragma once

#include "tape/TapeConfig.hpp"
#include "tape/tapes/ITape.hpp"

#include <cstddef>
#include <filesystem>
#include <functional>
#include <string>

namespace tape {

using FileTapeFactory =
    std::function<std::unique_ptr<ITape>(std::filesystem::path)>;

struct SorterBase {
public:
  SorterBase(std::size_t memory_limit_bytes, std::filesystem::path tmp_dir);

  virtual ~SorterBase() = default;
  virtual void sort(ITape &input, ITape &output, FileTapeFactory factory);

protected:
  virtual std::vector<std::unique_ptr<ITape>>
  sort_map_stage(ITape &input, FileTapeFactory factory) = 0;

  virtual void sort_reduce_stage(std::span<std::unique_ptr<ITape>> tmp_tapes,
                                 ITape &output);

  std::filesystem::path dispense_tmp(std::size_t handle);

  std::size_t memory_limit;
  std::size_t max_elements;
  std::filesystem::path tmp_dir;
};

} // namespace tape
