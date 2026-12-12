#pragma once
#include <stdint.h>
#include <stddef.h>

namespace zona {
struct BaseMessage {
  char tipo[16];
  uint8_t baseId;
  uint32_t seq;
  bool team1;
  bool team2;
  bool reset;
};
static_assert(sizeof(BaseMessage) == 28, "Protocolo das bases deve ter 28 bytes");
static_assert(offsetof(BaseMessage, seq) == 20, "Layout de seq deve coincidir com as bases");

class ReadyGate {
 public:
  void arm(bool enabled, uint32_t now) {
    enabled_ = enabled;
    blue_ = red_ = counting_ = false;
    since_ = now;
  }
  bool accept(uint8_t base, uint32_t now) {
    if (!enabled_ || base < 1 || base > 2) return false;
    bool &flag = base == 1 ? blue_ : red_;
    if (flag) return false;
    flag = true;
    if (blue_ && red_) { counting_ = true; since_ = now; }
    return true;
  }
  bool pollStart(uint32_t now) {
    if (!enabled_ || !counting_ || uint32_t(now - since_) < 10000U) return false;
    enabled_ = counting_ = false;
    return true;
  }
  bool waiting() const { return enabled_; }
  bool blueReady() const { return blue_; }
  bool redReady() const { return red_; }
  bool counting() const { return counting_; }
  uint32_t countdownElapsed(uint32_t now) const {
    return counting_ ? uint32_t(now - since_) : 0;
  }
  uint32_t remaining(uint32_t now) const {
    uint32_t elapsed = countdownElapsed(now);
    return counting_ && elapsed < 10000U ? 10000U - elapsed : 0;
  }
 private:
  bool enabled_ = false, blue_ = false, red_ = false, counting_ = false;
  uint32_t since_ = 0;
};

class ResetBurst {
 public:
  void start(uint32_t now) { remaining_ = 8; last_ = now - 80U; }
  bool due(uint32_t now) {
    if (!remaining_ || uint32_t(now - last_) < 80U) return false;
    --remaining_;
    last_ = now;
    return true;
  }
  uint8_t remaining() const { return remaining_; }
 private:
  uint8_t remaining_ = 0;
  uint32_t last_ = 0;
};
}
