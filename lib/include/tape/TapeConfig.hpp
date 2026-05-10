#pragma once

#include <chrono>
#include <filesystem>
#include <string>

namespace tape {

using clock_t = std::chrono::milliseconds;

namespace details {
using namespace std::chrono_literals;

struct TapeConfig {
  clock_t delay_read = 0ms;
  clock_t delay_write = 0ms;
  clock_t delay_shift = 0ms;
  clock_t delay_rewind = 0ms;

  static TapeConfig load(std::filesystem::path path_to_config);
};

} // namespace details

using TapeConfig = details::TapeConfig;

} // namespace tape
