#pragma once
#include <stdint.h>

// Stable edges for menus, stable levels for holds, no auto-repeat.
class DebouncedButton {
 public:
  void begin(bool down, uint32_t now) {
    raw_ = stable_ = down;
    changed_ = now;
    pressed_ = released_ = false;
    enabled_ = !down;  // A button held at power-up must first be released.
  }
  void update(bool down, uint32_t now) {
    pressed_ = released_ = false;
    if (down != raw_) { raw_ = down; changed_ = now; }
    if (raw_ != stable_ && uint32_t(now - changed_) >= 30U) {
      stable_ = raw_;
      if (!stable_) { released_ = true; enabled_ = true; }
      else if (enabled_) pressed_ = true;
    }
  }
  bool down() const { return stable_ && enabled_; }
  bool pressed() const { return pressed_; }
  bool released() const { return released_; }
 private:
  bool raw_ = false, stable_ = false, enabled_ = true;
  bool pressed_ = false, released_ = false;
  uint32_t changed_ = 0;
};
