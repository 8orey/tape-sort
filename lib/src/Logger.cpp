#include "tape/Logger.hpp"

#include <filesystem>
#include <format>
#include <fstream>
#include <ios>
#include <iostream>

namespace tape {

namespace {

void idle_deleter(std::ostream *) {}

void default_deleter(std::ostream *ptr) { delete ptr; }
} // namespace

Logger::Logger(logger_ptr_type os) : output(std::move(os)) {}

Logger::Logger(std::ostream &os) : output(&os, idle_deleter) {}

Logger::Logger(std::filesystem::path path_to_output)
    : output(nullptr, default_deleter) {

  auto fs = new std::ofstream(path_to_output);
  output = logger_ptr_type(fs, default_deleter);
  if (!fs->is_open()) {
    throw std::ios_base::failure("[benches] Failed to open log file");
  }
}

Logger Logger::null_logger() { return Logger(logger_ptr_type{}); }

} // namespace tape
