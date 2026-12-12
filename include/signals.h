#pragma once
#include <stdint.h>
#include "game_logic.h"

// V2 pulses use the local GPIO controller; its timer switches them off.
class SoundPattern {
 public:
  void clear() { count_ = index_ = 0; pending_ = false; }
  void ready(uint32_t now) { clear(); origin_ = "READY_REMOTE"; add(500); begin(now); }
  void start(uint32_t now) { clear(); origin_ = "START_LOCAL"; add(700); begin(now); }
  void test(uint32_t now) { clear(); origin_ = "ADMIN_TEST"; add(5000); begin(now); }
  void event(zona::Mode mode, zona::Event event, bool finished, uint32_t now) {
    clear();
    static const char *const names[] = {
      "NONE", "CAPTURED", "ARMED", "DISARMED", "CONQUERED", "SABOTAGE_ON",
      "SABOTAGE_OFF", "DETONATED", "SABOTAGE_COMPLETE", "TIME_EXPIRED", "ABORTED"
    };
    origin_ = names[static_cast<uint8_t>(event)];
    using zona::Event;
    switch (event) {
      case Event::Captured: add(1000); break;
      case Event::Armed: add(250); add(250); break;
      case Event::Disarmed: add(180); add(180); add(180); break;
      case Event::Conquered: add(600); add(600); break;
      case Event::SabotageOn: add(350); add(700); break;
      case Event::SabotageOff: add(700); add(250); break;
      case Event::Detonated: add(3000); break;
      case Event::SabotageComplete: add(1500); add(500); break;
      case Event::TimeExpired:
      case Event::Aborted: add(mode == zona::Mode::Dominacao ? 5000 : 1500); break;
      default: break;
    }
    if (finished && event != Event::TimeExpired && event != Event::Aborted) add(1000);
    begin(now);
  }
  bool poll(uint32_t now, uint16_t &duration) {
    if (!pending_ || uint32_t(now - since_) < wait_) return false;
    if (index_ >= count_) { pending_ = false; return false; }
    duration = pulses_[index_++];
    since_ = now;
    wait_ = uint32_t(duration) + 200U;
    return true;
  }
  const char *origin() const { return origin_; }
  bool busy() const { return pending_; }
 private:
  const char *origin_ = "NONE";
  uint16_t pulses_[6] = {};
  uint8_t count_ = 0, index_ = 0;
  bool pending_ = false;
  uint32_t since_ = 0, wait_ = 0;
  void add(uint16_t duration) { if (count_ < 6) pulses_[count_++] = duration; }
  void begin(uint32_t now) { since_ = now; wait_ = 0; pending_ = count_ != 0; }
};
