#include <charconv>
#include <cstdlib>
#include <list>
#include <memory>
#include <print>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "tape/TapeConfig.hpp"
#include "tape/sorters/MergeSorter.hpp"
#include "tape/sorters/SorterBase.hpp"
#include "tape/sorters/ThreadSorter.hpp"
#include "tape/tapes/DelayedTape.hpp"
#include "tape/tapes/FileTape.hpp"
#include "tape/tapes/LogTape.hpp"

std::optional<std::string_view> get_arg(std::string_view name,
                                        std::span<std::string_view> args) {
  auto it = std::ranges::find(args, name);
  if (it != args.end()) {
    return *std::next(it);
  }
  return std::nullopt;
}

bool get_flag(std::string_view name, std::span<std::string_view> args) {
  return std::ranges::find(args, name) != args.end();
}

int main(int argc, char **argv) {
  std::vector<std::string_view> args(argc);
  for (int i = 0; i < argc; ++i) {
    args[i] = argv[i];
  }

  bool use_threading = get_flag("--use-threading", args);
  bool use_logging = get_flag("--verbose", args);

  std::filesystem::path input;
  std::filesystem::path output;
  std::filesystem::path time_config_path;
  std::uint32_t mem_limit = 0;
  try {
    input = get_arg("--input", args).value();
    output = get_arg("--output", args).value();
    time_config_path = get_arg("--time-config", args).value();
    auto memory_limit_str = get_arg("--mem-limit", args);

    auto res = std::from_chars(
        memory_limit_str->data(),
        memory_limit_str->data() + memory_limit_str->size(), mem_limit);
    if (res.ec != std::errc()) {
      throw std::runtime_error("Failed to parse memory limit");
    }
  } catch (const std::exception &e) {
    std::println(stderr, "Failed to parse CLI args");
    std::println(stderr, "Usage: <app> --input <path> --output <path> "
                         "--mem-limit <number> [--use-threading] [--verbose]");
    return EXIT_FAILURE;
  }

  std::unique_ptr<tape::SorterBase> sorter;
  if (use_threading) {
    sorter = std::make_unique<tape::ThreadSorter>(mem_limit, "./tmp");
  } else {
    sorter = std::make_unique<tape::MergeSorter>(mem_limit, "./tmp");
  }

  auto config = tape::TapeConfig::load(time_config_path);

  auto file_tape_pipeline =
      [use_logging,
       config](std::filesystem::path path,
               bool delete_in_dtor) -> std::unique_ptr<tape::ITape> {
    auto file_tape = std::make_unique<tape::FileTape>(path, delete_in_dtor);
    file_tape->rewind();
    auto delayed_tape =
        std::make_unique<tape::DelayedTape>(std::move(file_tape), config);

    if (use_logging) {
      return std::make_unique<tape::LogTape>(path, std::move(delayed_tape),
                                             tape::Logger{std::cout});
    }
    return std::move(delayed_tape);
  };

  auto input_tape = file_tape_pipeline(input, false);
  auto output_tape = file_tape_pipeline(output, false);

  tape::FileTapeFactory factory =
      [file_tape_pipeline](std::filesystem::path path) {
        return file_tape_pipeline(path, true);
      };

  sorter->sort(*input_tape, *output_tape, std::move(factory));

  return EXIT_SUCCESS;
}
