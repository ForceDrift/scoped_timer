#pragma once

#include <chrono>
#include <cstddef>
#include <ctime>
#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
// learn about template metaprogramming check, call_backs, handle move
template <typename T = std::chrono::milliseconds> class ScopedTimer {

public:
  using Clock = std::chrono::steady_clock;
  using Callback = std::function<void(std::string_view, long long duration)>;

  static_assert(std::is_same_v<T, std::chrono::milliseconds> ||
                std::is_same_v<T, std::chrono::seconds>);

  // name
  explicit ScopedTimer(const std::string_view &name, Callback cb = nullptr)
      : m_name(name), m_start(Clock::now()), m_cb(cb) {}
  ~ScopedTimer() noexcept {
    //
    auto end_time = Clock::now();
    auto duration = std::chrono::duration_cast<T>(end_time - m_start).count();
    // std::cout << duration;
    if (m_cb) {
      m_cb(m_name, duration);
    }
  }
  ScopedTimer(ScopedTimer &) = default;
  ScopedTimer(ScopedTimer &&rhs)
      : m_name{std::move(rhs.m_name)},
        m_start{std::exchange(rhs.m_start, m_start)},
        m_cb(std::move(rhs.m_cb)) {
    return *this;
  };

  ScopedTimer operator=(ScopedTimer &&) { return *this; };

private:
  std::string m_name;
  Clock::time_point m_start;
  Callback m_cb;
};
