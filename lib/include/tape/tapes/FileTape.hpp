#pragma once

#include "tape/tapes/ITape.hpp"
#include "tape/tapes/StreamTape.hpp"

#include <filesystem>
#include <fstream>

namespace tape {

struct FileTape : ITape {
  FileTape(std::filesystem::path path, bool delete_in_dtor = false)
      : fstream(path, std::ios::in | std::ios::out | std::ios::binary),
        stream_tape(fstream), path(std::move(path)),
        delete_in_dtor(delete_in_dtor) {}

  ~FileTape() override {
    if (delete_in_dtor) {
      fstream.close();
      std::filesystem::remove(path);
    }
  }

  std::int32_t read() override { return stream_tape.read(); }
  std::streampos carrette() const override { return stream_tape.carrette(); }
  void write(std::int32_t value) override { stream_tape.write(value); }
  void next() override { stream_tape.next(); }
  void prev() override { stream_tape.prev(); }
  void rewind() override { stream_tape.rewind(); }
  bool isEnd() const override { return stream_tape.isEnd(); }

private:
  std::fstream fstream;
  StreamTape stream_tape;
  std::filesystem::path path;
  bool delete_in_dtor;
};

} // namespace tape
