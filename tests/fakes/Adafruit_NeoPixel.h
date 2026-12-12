#pragma once
#include <Arduino.h>
#define NEO_GRB 1
#define NEO_KHZ800 2
class Adafruit_NeoPixel {
 public:
  Adafruit_NeoPixel(int, uint8_t pin, int) : pin_(pin) {}
  void begin() {}
  void setBrightness(uint8_t) {}
  void clear() { memset(data_, 0, sizeof(data_)); }
  void show() { memcpy(Fake::pixels[pin_], data_, sizeof(data_)); ++Fake::now; }
  uint32_t Color(uint8_t r,uint8_t g,uint8_t b) { return uint32_t(r)<<16 | uint32_t(g)<<8 | b; }
  void setPixelColor(uint8_t pixel, uint32_t value) { if (pixel < 12) data_[pixel] = value; }
 private:
  uint8_t pin_;
  uint32_t data_[12] = {};
};
