#pragma once
class FakeWire {
 public:
  void begin(int, int) {}
  void setTimeOut(int) {}
};
static FakeWire Wire;
