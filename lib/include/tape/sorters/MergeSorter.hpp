#pragma once

#include "tape/sorters/SorterBase.hpp"
#include "tape/tapes/ITape.hpp"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <vector>

namespace tape {

struct MergeSorter : SorterBase {
  MergeSorter(std::size_t memory_limit_bytes, std::filesystem::path tmp_dir);

  virtual ~MergeSorter() = default;

  std::vector<std::unique_ptr<ITape>>
  sort_map_stage(ITape &input, FileTapeFactory factory) override;
};

} // namespace tape
