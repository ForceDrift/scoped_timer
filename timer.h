#pragma once

#include <chrono>
#include <cstddef>
#include <ctime>
#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

template <typename Duration = std::chrono::milliseconds,
          typename CB_type = long long>
class ScopedTimer {

public:
  using Clock = std::chrono::steady_clock;
  using Callback = std::function<void(std::string_view, CB_type)>;

  static_assert(std::is_same_v<Duration, std::chrono::milliseconds> ||
                std::is_same_v<Duration, std::chrono::seconds>);

  // name
  explicit ScopedTimer(const std::string_view &name, Callback cb = nullptr)
      : m_name(name), m_start(Clock::now()), m_cb(cb) {}
  ~ScopedTimer() noexcept { stop(); }

  ScopedTimer(ScopedTimer &) = default;
  ScopedTimer(ScopedTimer &&rhs)
      : m_name{std::move(rhs.m_name)}, m_start{rhs.m_start},
        m_cb(std::move(rhs.m_cb)) {
    rhs.m_stopped = true;
  };

  ScopedTimer operator=(ScopedTimer &&rhs) {
    if (rhs != this) {
      stop();
      m_name = std::move(rhs.m_name);
      m_cb = std::move(rhs.m_cb);
      m_start = rhs.m_start;
      rhs.m_stopped = true;
    }

    return *this;
  };

  void stop() noexcept {
    if (m_stopped) {
      return;
    }
    m_stopped = true;

    //
    auto end_time = Clock::now();
    auto duration =
        std::chrono::duration_cast<Duration>(end_time - m_start).count();
    // std::cout << duration;
    if (m_cb) {
      m_cb(m_name, duration);
    }
  }

private:
  std::string m_name;
  Clock::time_point m_start;
  Callback m_cb;
  bool m_stopped = false;
};
