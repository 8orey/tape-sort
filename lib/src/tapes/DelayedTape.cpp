#include "tape/tapes/DelayedTape.hpp"

#include "tape/TapeConfig.hpp"

#include <chrono>
#include <functional>
#include <thread>

namespace tape {

namespace {

void call_with_delay(clock_t clock, std::function<void()> func) {
  auto start = std::chrono::steady_clock::now();
  func();
  std::this_thread::sleep_until(start + clock);
}

} // namespace

std::int32_t DelayedTape::read() {
  std::int32_t result = 0;
  call_with_delay(config.delay_read,
                  [this, &result] { result = inner_tape->read(); });
  return result;
}

std::streampos DelayedTape::carrette() const { return inner_tape->carrette(); }
void DelayedTape::write(std::int32_t value) {
  call_with_delay(config.delay_write,
                  [this, value] { inner_tape->write(value); });
}
void DelayedTape::next() {
  call_with_delay(config.delay_shift, [this] { inner_tape->next(); });
}
void DelayedTape::prev() {
  call_with_delay(config.delay_shift, [this] { inner_tape->prev(); });
}
void DelayedTape::rewind() {
  call_with_delay(config.delay_rewind, [this] { inner_tape->rewind(); });
}
bool DelayedTape::isEnd() const { return inner_tape->isEnd(); }

} // namespace tape
