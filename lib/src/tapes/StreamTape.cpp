#include "tape/tapes/StreamTape.hpp"

#include "tape/tapes/ITape.hpp"

#include <iostream>

namespace tape {

namespace {

constexpr std::streamoff BLOCK_SIZE = sizeof(std::int32_t);

}

std::int32_t StreamTape::read() {
  std::int32_t value = 0;
  stream->read(reinterpret_cast<char *>(&value), BLOCK_SIZE);
  stream->seekg(-BLOCK_SIZE, std::ios::cur);
  return value;
}

std::streampos StreamTape::carrette() const { return stream->tellg(); }

void StreamTape::write(std::int32_t value) {
  stream->write(reinterpret_cast<char *>(&value), BLOCK_SIZE);
  stream->seekp(-BLOCK_SIZE, std::ios::cur);
}

void StreamTape::next() {
  stream->seekp(BLOCK_SIZE, std::ios::cur);
  stream->seekg(BLOCK_SIZE, std::ios::cur);
}

void StreamTape::prev() {
  stream->seekp(-BLOCK_SIZE, std::ios::cur);
  stream->seekg(-BLOCK_SIZE, std::ios::cur);
}

void StreamTape::rewind() {
  stream->seekp(0, std::ios::beg);
  stream->seekg(0, std::ios::beg);
}

bool StreamTape::isEnd() const {
  auto current = stream->tellg();
  return current >= size;
}

} // namespace tape
