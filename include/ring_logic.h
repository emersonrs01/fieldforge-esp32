#pragma once
#include <stdint.h>

namespace zona {
struct RingFrame { uint8_t blue = 0, red = 0; };
inline uint8_t progressPixels(uint32_t elapsed, uint32_t duration) {
  if (!duration) return 0;
  if (elapsed >= duration) return 12;
  return static_cast<uint8_t>((uint64_t(elapsed) * 12U) / duration);
}
inline RingFrame ownerFrame(uint8_t owner) {
  RingFrame frame;
  frame.blue = owner == 1 ? 12 : 0;
  frame.red = owner == 2 ? 12 : 0;
  return frame;
}
inline RingFrame captureFrame(uint8_t owner, uint8_t candidate, uint32_t elapsed, uint32_t duration) {
  RingFrame frame = ownerFrame(owner);
  if (candidate == 1) frame.blue = progressPixels(elapsed, duration);
  if (candidate == 2) frame.red = progressPixels(elapsed, duration);
  return frame;
}
}
