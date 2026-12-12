#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <vector>
#include <string>
#include <deque>
#define HIGH 1
#define LOW 0
#define OUTPUT 3
#define INPUT_PULLUP 5
namespace Fake {
struct Write { uint32_t at; uint8_t pin; int value; };
struct Tx { uint8_t mac[6]; std::vector<uint8_t> data; };
static uint32_t now = 0;
static int pins[40] = {};
static bool radioFails = false, displayWorks = true;
static uint32_t pixels[40][12] = {};
static std::vector<Write> writes;
static std::vector<Tx> sent;
static std::string log;
inline void write(uint8_t pin, int value) {
  pins[pin] = value;
  writes.push_back({now, pin, value});
}
inline void reset() {
  now = 0; radioFails = false; displayWorks = true;
  memset(pins, 0, sizeof(pins)); memset(pixels, 0, sizeof(pixels));
  pins[32] = pins[33] = pins[25] = HIGH;
  writes.clear(); sent.clear(); log.clear();
}
}
inline uint32_t millis() { return Fake::now; }
inline void pinMode(uint8_t, int) {}
inline int digitalRead(uint8_t pin) { return Fake::pins[pin]; }
inline void digitalWrite(uint8_t pin, int value) { Fake::write(pin, value); }
class FakeSerial {
 public:
  void begin(unsigned long) {}
  int available() { return int(input_.size()); }
  int read() { int c = input_.front(); input_.pop_front(); return c; }
  void push(char value) { input_.push_back(value); }
  void clear() { input_.clear(); }
  void printf(const char *format, ...) {
    char buffer[1024];
    va_list args; va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args); va_end(args);
    Fake::log += buffer;
    ++Fake::now; // Explicitly simulate Serial latency: exposes stale millis snapshots.
  }
  void println(const char *text) { Fake::log += text; Fake::log += "\n"; ++Fake::now; }
 private:
  std::deque<char> input_;
};
static FakeSerial Serial;
