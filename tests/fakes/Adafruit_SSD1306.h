#pragma once
#include <Arduino.h>
#include <Wire.h>
#define SSD1306_WHITE 1
#define SSD1306_SWITCHCAPVCC 2
class Adafruit_SSD1306 {
 public:
  Adafruit_SSD1306(int, int, FakeWire *, int) {}
  bool begin(int, int) { return Fake::displayWorks; }
  void clearDisplay() {}
  void setTextColor(int) {}
  void setTextWrap(bool) {}
  void setTextSize(uint8_t) {}
  void setCursor(int, int) {}
  void print(const char *) {}
  void drawLine(int,int,int,int,int) {}
  void drawRect(int,int,int,int,int) {}
  void fillRect(int,int,int,int,int) {}
  void display() { ++Fake::now; }
};
