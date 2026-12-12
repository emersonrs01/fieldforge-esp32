#pragma once
#include <stdint.h>

// Single owner: only the Arduino loop may change this state or the GPIO.
class SirenTimer {
 public:
  void request(uint32_t now, uint32_t duration) {
    if (!duration) { stop(); return; }
    if (!active_) highSince_ = now;
    since_ = now;
    duration_ = duration;
    active_ = true;
  }
  void stop() { active_ = false; }
  bool active() const { return active_; }
  bool expired(uint32_t now) const { return active_ && uint32_t(now - since_) >= duration_; }
  uint32_t elapsed(uint32_t now) const { return active_ ? uint32_t(now - since_) : 0; }
  uint32_t highSpan(uint32_t now) const { return active_ ? uint32_t(now - highSince_) : 0; }
  uint32_t startedAt() const { return since_; }
  uint32_t duration() const { return duration_; }
 private:
  bool active_ = false;
  uint32_t since_ = 0, highSince_ = 0, duration_ = 0;
};

enum class TestEdge : uint8_t { None, High, Low };
class SirenCycle {
 public:
  void start(uint32_t now) { enabled_ = true; high_ = true; since_ = now; }
  void stop() { enabled_ = high_ = false; }
  bool enabled() const { return enabled_; }
  bool high() const { return high_; }
  TestEdge update(uint32_t now) {
    if (!enabled_ || uint32_t(now - since_) < 5000U) return TestEdge::None;
    since_ = now;  // No catch-up pulses after a delayed iteration.
    high_ = !high_;
    return high_ ? TestEdge::High : TestEdge::Low;
  }
 private:
  bool enabled_ = false, high_ = false;
  uint32_t since_ = 0;
};
