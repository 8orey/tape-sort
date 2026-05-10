#include "tape/TapeConfig.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <ranges>
#include <string>

namespace tape::details {

namespace {
using entry_type = std::pair<std::string_view, clock_t TapeConfig::*>;

consteval auto make_fields_map() {
  std::array names_to_pointers = {
      entry_type{"delay_read", &TapeConfig::delay_read},
      entry_type{"delay_write", &TapeConfig::delay_write},
      entry_type{"delay_shift", &TapeConfig::delay_shift},
      entry_type{"delay_rewind", &TapeConfig::delay_rewind}};
  return names_to_pointers;
}

constexpr auto names_to_pointers = make_fields_map();

} // namespace

TapeConfig TapeConfig::load(std::filesystem::path path_to_config) {
  TapeConfig config;
  std::ifstream file(path_to_config);

  std::string key;
  std::uint32_t value;
  while (file >> key >> value) {
    auto it = std::ranges::find(names_to_pointers, key, &entry_type::first);
    if (it != names_to_pointers.end()) {
      config.*it->second = clock_t{value};
    }
  }
  return config;
}

} // namespace tape::details
