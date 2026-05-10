#include "tape/tapes/LogTape.hpp"
#include "tape/tapes/ITape.hpp"
#include "tape/tapes/LogTape.hpp"

#include <cstdint>
#include <format>
#include <ios>
#include <string_view>

namespace tape {

void LogTape::pretty_log(std::string_view descr) const {
  std::size_t pos = inner_tape->carrette();
  logger.println("{} | {:>3}: {}", name, pos, descr);
}

std::int32_t LogTape::read() {
  ++statistics.read;
  auto value = inner_tape->read();
  pretty_log(std::format("read \"{}\"", value));
  return value;
}

void LogTape::write(std::int32_t value) {
  ++statistics.write;
  pretty_log(std::format("write \"{}\"", value));
  return inner_tape->write(value);
}

std::streampos LogTape::carrette() const {
  pretty_log("carrette");
  return inner_tape->carrette();
}

void LogTape::next() {
  ++statistics.next;
  pretty_log("next");
  return inner_tape->next();
}

void LogTape::prev() {
  ++statistics.prev;
  pretty_log("prev");
  return inner_tape->prev();
}

void LogTape::rewind() {
  ++statistics.rewind;
  pretty_log("rewind");
  return inner_tape->rewind();
}

bool LogTape::isEnd() const {
  pretty_log("is_eof");
  return inner_tape->isEnd();
}

Statistics LogTape::get_statistics() const { return statistics; }

} // namespace tape
