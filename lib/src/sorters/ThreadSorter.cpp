#include "tape/sorters/ThreadSorter.hpp"

#include "tape/tapes/ITape.hpp"

#include "SyncQueue.hpp"

#include <algorithm>
#include <cstdint>
#include <ctime>
#include <filesystem>

namespace tape {

namespace {

constexpr std::size_t BUFFERS_COUNT = 3;

}

ThreadSorter::ThreadSorter(std::size_t memory_limit_bytes,
                           std::filesystem::path tmp_dir)
    : SorterBase(memory_limit_bytes / BUFFERS_COUNT, std::move(tmp_dir)) {}

std::vector<std::unique_ptr<ITape>>
ThreadSorter::sort_map_stage(ITape &input, FileTapeFactory factory) {
  using buffer_t = std::vector<std::int32_t>;

  SyncQueue<buffer_t> empty;
  SyncQueue<buffer_t> filled;
  SyncQueue<buffer_t> sorted;
  std::vector<std::unique_ptr<ITape>> tmp_tapes;

  for (std::size_t i = 0; i < BUFFERS_COUNT; ++i) {
    buffer_t buf;
    buf.reserve(max_elements);
    empty.push(std::move(buf));
  }

  std::thread empty_to_filled([&] {
    while (!input.isEnd()) {
      buffer_t buf = *empty.pop();
      buf.clear();

      for (; !input.isEnd() && buf.size() < max_elements;) {
        buf.push_back(input.read());
        input.next();
      }

      filled.push(std::move(buf));
    }
    filled.set_finished();
  });

  std::thread filled_to_sorted([&] {
    for (auto buf = filled.pop(); buf.has_value(); buf = filled.pop()) {
      std::ranges::sort(*buf);
      sorted.push(std::move(*buf));
    }
    sorted.set_finished();
  });

  std::thread sorted_to_tapes([&] {
    std::size_t chunk_idx = 0;
    for (auto buf = sorted.pop(); buf.has_value(); buf = sorted.pop()) {

      auto tmp_tape = factory(dispense_tmp(chunk_idx++));

      for (std::int32_t val : *buf) {
        tmp_tape->write(val);
        tmp_tape->next();
      }

      empty.push(std::move(*buf));

      tmp_tape->rewind();
      tmp_tapes.push_back(std::move(tmp_tape));
    }
    // empty.set_finished();
  });

  empty_to_filled.join();
  filled_to_sorted.join();
  sorted_to_tapes.join();

  return tmp_tapes;
}

} // namespace tape
