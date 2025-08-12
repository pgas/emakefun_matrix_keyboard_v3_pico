#ifndef EMAKEFUN_DEBOUNCER_H_
#define EMAKEFUN_DEBOUNCER_H_

#include "pico/stdlib.h"
#include <stdint.h>

namespace emakefun {
template <typename T>
class Debouncer {
 public:
  static constexpr uint64_t kDefaultDebounceDurationMs = 20;

  Debouncer(const T& value, uint64_t debounce_duration_ms = kDefaultDebounceDurationMs)
      : debouncing_value_(value), last_value_(value), debounce_duration_ms_(debounce_duration_ms) {
  }

  const T& Debounce(const T& value) {
    uint64_t current_time = to_ms_since_boot(get_absolute_time());
    if (start_debounce_time_ == UINT64_MAX || value != debouncing_value_) {
      debouncing_value_ = value;
      start_debounce_time_ = current_time;
    } else if (last_value_ != debouncing_value_ && current_time - start_debounce_time_ >= debounce_duration_ms_) {
      last_value_ = debouncing_value_;
    }

    return last_value_;
  }

  inline const T& operator()(const T& value) {
    return Debounce(value);
  }

  inline const T& operator=(const T& value) {
    return Debounce(value);
  }

  inline const T& operator()() const {
    return last_value_;
  }

 private:
  T debouncing_value_;
  T last_value_;
  const uint64_t debounce_duration_ms_ = kDefaultDebounceDurationMs;
  uint64_t start_debounce_time_ = UINT64_MAX;
};
}  // namespace emakefun

#endif