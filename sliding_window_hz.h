#ifndef SLIDING_WINDOW_HZ_H
#define SLIDING_WINDOW_HZ_H

#include <chrono>
#include <cstdint>
#include <deque>
#include <optional>

/// Arrival-rate over a trailing time window, capped by record count.
/// Whichever bound is hit first wins (default ~2 s or 100k samples).
class SlidingWindowHz {
public:
  explicit SlidingWindowHz(double window_sec = 2.0, std::size_t max_records = 100000)
    : window_sec_(window_sec > 0.0 ? window_sec : 2.0)
    , max_records_(max_records > 1 ? max_records : 100000)
  {}

  void noteNow()
  {
    note(nowNs());
  }

  void note(int64_t now_ns)
  {
    stamps_.push_back(now_ns);
    if (stamps_.size() > max_records_)
      stamps_.pop_front();
    const int64_t cutoff = now_ns - static_cast<int64_t>(window_sec_ * 1e9);
    while (!stamps_.empty() && stamps_.front() < cutoff)
      stamps_.pop_front();
  }

  std::optional<double> hz() const
  {
    if (stamps_.size() < 2)
      return std::nullopt;
    const double dt = static_cast<double>(stamps_.back() - stamps_.front()) * 1e-9;
    if (dt <= 0.0)
      return std::nullopt;
    return static_cast<double>(stamps_.size() - 1) / dt;
  }

  std::size_t size() const { return stamps_.size(); }

  double spanSec() const
  {
    if (stamps_.size() < 2)
      return 0.0;
    return static_cast<double>(stamps_.back() - stamps_.front()) * 1e-9;
  }

  static int64_t nowNs()
  {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
  }

private:
  double window_sec_;
  std::size_t max_records_;
  std::deque<int64_t> stamps_;
};

#endif // SLIDING_WINDOW_HZ_H
