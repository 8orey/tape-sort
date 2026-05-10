#include "tape/sorters/SorterBase.hpp"

#include <algorithm>
#include <filesystem>
#include <format>
#include <memory>
#include <queue>
#include <stdexcept>
#include <vector>

namespace tape {

std::filesystem::path SorterBase::dispense_tmp(std::size_t handle) {
  return tmp_dir / std::format("chunk_{}.bin", handle);
}

SorterBase::SorterBase(std::size_t memory_limit_bytes,
                       std::filesystem::path tmp_dir)
    : memory_limit(memory_limit_bytes), tmp_dir(std::move(tmp_dir)),
      max_elements(memory_limit / sizeof(std::int32_t)) {
  if (max_elements == 0) {
    throw std::runtime_error("Memory limit too low");
  }
  std::filesystem::create_directories(this->tmp_dir);
}

void SorterBase::sort(ITape &input, ITape &output, FileTapeFactory factory) {
  auto tmp_tapes = sort_map_stage(input, std::move(factory));
  sort_reduce_stage(tmp_tapes, output);
}

struct Node {
  int32_t value;
  size_t tape_idx;
  bool operator>(const Node &other) const { return value > other.value; }
};

void SorterBase::sort_reduce_stage(std::span<std::unique_ptr<ITape>> tmp_tapes,
                                   ITape &output) {
  std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq{};

  for (size_t i = 0; i < tmp_tapes.size(); ++i) {
    pq.push({tmp_tapes[i]->read(), i});
  }

  while (!pq.empty()) {
    Node current = pq.top();
    pq.pop();

    output.write(current.value);
    output.next();

    ITape *tape = tmp_tapes[current.tape_idx].get();
    tape->next();
    if (!tape->isEnd()) {
      pq.push({tape->read(), current.tape_idx});
    }
  }
}

} // namespace tape
