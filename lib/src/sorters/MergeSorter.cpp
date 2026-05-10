#include "tape/sorters/MergeSorter.hpp"

#include "tape/tapes/ITape.hpp"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <vector>

namespace tape {

MergeSorter::MergeSorter(std::size_t memory_limit_bytes,
                         std::filesystem::path tmp_dir)
    : SorterBase(memory_limit_bytes, std::move(tmp_dir)) {}

std::vector<std::unique_ptr<ITape>>
MergeSorter::sort_map_stage(ITape &input, FileTapeFactory factory) {
  std::vector<std::int32_t> buffer;
  buffer.reserve(max_elements);
  std::vector<std::unique_ptr<ITape>> tmp_tapes;

  for (std::size_t chunk_idx = 0; !input.isEnd(); ++chunk_idx) {
    buffer.clear();
    while (!input.isEnd() && buffer.size() < max_elements) {
      buffer.push_back(input.read());
      input.next();
    }

    std::sort(buffer.begin(), buffer.end());

    auto tmp_tape = factory(dispense_tmp(chunk_idx));

    for (std::int32_t val : buffer) {
      tmp_tape->write(val);
      tmp_tape->next();
    }

    tmp_tape->rewind();
    tmp_tapes.push_back(std::move(tmp_tape));
  }

  return tmp_tapes;
}

} // namespace tape
