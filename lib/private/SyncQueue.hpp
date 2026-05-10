#pragma once

#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>

namespace tape {

template <typename T> struct SyncQueue {

  void push(T item) {
    {
      std::lock_guard lock(mutex);
      queue.push(std::move(item));
    }
    cv.notify_one();
  }

  std::optional<T> pop() {
    std::unique_lock lock(mutex);
    cv.wait(lock, [this] { return !queue.empty() || finished; });
    if (queue.empty()) {
      return std::nullopt;
    }
    T result = queue.front();
    queue.pop();
    return result;
  }

  void set_finished() {
    {
      std::lock_guard lock(mutex);
      finished = true;
    }
    cv.notify_all();
  }

private:
  std::queue<T> queue;
  std::mutex mutex;
  std::condition_variable cv;
  bool finished = false;
};

} // namespace tape
