#pragma once

#include <filesystem>
#include <format>
#include <iostream>
#include <memory>
#include <utility>

namespace tape {

struct Logger {
  explicit Logger(std::ostream &os);
  explicit Logger(std::filesystem::path path_to_output);

  template <typename... Args>
  void println(std::format_string<Args...> fmt, Args &&...args) const {
    if (output) {
      *output << std::format(fmt, std::forward<Args>(args)...) << std::endl;
    }
  }

  static Logger null_logger();

private:
  using deleter_type = void (*)(std::ostream *);
  using logger_ptr_type = std::shared_ptr<std::ostream>;

  explicit Logger(logger_ptr_type os);
  logger_ptr_type output;
};

} // namespace tape
