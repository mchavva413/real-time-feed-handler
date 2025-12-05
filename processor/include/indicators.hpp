#pragma once
#include <deque>
#include <chrono>
#include <string>

struct Tick {
  std::chrono::system_clock::time_point ts;
  double bid, ask, last;
  uint64_t volume;
};

class RollingIndicator {
public:
  RollingIndicator(std::chrono::seconds window = std::chrono::seconds(60));
  void addTick(const Tick& t);
  void prune_old(const std::chrono::system_clock::time_point& now);
  double vwap() const;
  double volatility() const;
  double ma(size_t n) const;
  double spread() const;
  double last_price() const;
  uint64_t volume_agg() const;
private:
  std::deque<Tick> window_;
  std::chrono::seconds window_size_;
  double sum_px_vol_;
  uint64_t sum_vol_;
  double mean_;
  double m2_;
  size_t count_;
};
