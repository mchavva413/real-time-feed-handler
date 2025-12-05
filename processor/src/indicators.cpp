#include "indicators.hpp"
#include <cmath>

RollingIndicator::RollingIndicator(std::chrono::seconds window)
: window_size_(window), sum_px_vol_(0), sum_vol_(0),
  mean_(0), m2_(0), count_(0) {}

void RollingIndicator::addTick(const Tick& t){
  window_.push_back(t);
  double px = t.last;
  double vol = (double)t.volume;

  sum_px_vol_ += px * vol;
  sum_vol_ += t.volume;

  count_++;
  double d = px - mean_;
  mean_ += d / count_;
  m2_ += d * (px - mean_);
}

void RollingIndicator::prune_old(const std::chrono::system_clock::time_point& now){
  while(!window_.empty()){
    auto &front = window_.front();
    if(std::chrono::duration_cast<std::chrono::seconds>(now - front.ts) > window_size_){
      double px = front.last;
      double vol = (double)front.volume;

      sum_px_vol_ -= px * vol;
      sum_vol_ -= front.volume;

      window_.pop_front();
    } else break;
  }
}

double RollingIndicator::vwap() const {
  return sum_vol_ ? sum_px_vol_ / sum_vol_ : 0;
}

double RollingIndicator::volatility() const {
  if(count_ < 2) return 0;
  return std::sqrt(m2_ / (count_ - 1));
}

double RollingIndicator::ma(size_t n) const {
  if(window_.empty()) return 0;
  size_t use = std::min(n, window_.size());
  double s = 0;
  for(size_t i=0;i<use;i++)
    s += window_[window_.size()-1-i].last;
  return s / use;
}

double RollingIndicator::spread() const {
  if(window_.empty()) return 0;
  auto &t = window_.back();
  return t.ask - t.bid;
}

double RollingIndicator::last_price() const {
  return window_.empty() ? 0 : window_.back().last;
}

uint64_t RollingIndicator::volume_agg() const {
  return sum_vol_;
}
