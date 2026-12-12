#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "../include/base_logic.h"
#include "../include/ring_logic.h"
#include "../include/hardware_config.h"

static unsigned checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { \
  fprintf(stderr, "FAIL V2 line %d: %s\n", __LINE__, #expr); exit(1); } } while (0)

int main() {
  zona::ReadyGate gate;
  CHECK(!gate.accept(1, 0));
  gate.arm(true, 100);
  CHECK(!gate.accept(0, 100));
  CHECK(!gate.accept(3, 100));
  CHECK(gate.accept(1, 200));
  CHECK(gate.blueReady() && !gate.redReady() && !gate.counting());
  CHECK(!gate.accept(1, 500));
  CHECK(!gate.pollStart(100000));
  CHECK(gate.accept(2, 100000));
  CHECK(gate.counting());
  CHECK(gate.remaining(100000) == 10000);
  CHECK(!gate.pollStart(109999));
  CHECK(gate.remaining(109999) == 1);
  CHECK(gate.pollStart(110000));
  CHECK(!gate.pollStart(110001));
  CHECK(!gate.accept(2, 110002));
  gate.arm(true, 120000);
  CHECK(!gate.blueReady() && !gate.redReady() && !gate.counting());
  CHECK(gate.accept(2, 120001));
  CHECK(gate.accept(1, 120002));
  gate.arm(false, 120003);
  CHECK(!gate.pollStart(140000));
  CHECK(!gate.blueReady() && !gate.redReady());

  const uint32_t base = UINT32_MAX - 1000U;
  gate.arm(true, base);
  gate.accept(1, base + 1U);
  gate.accept(2, base + 2U);
  CHECK(!gate.pollStart(base + 10001U));
  CHECK(gate.pollStart(base + 10002U));
  CHECK(!gate.pollStart(base + 20000U));

  zona::ResetBurst reset;
  CHECK(!reset.due(0));
  reset.start(base);
  for (uint32_t i = 0; i < 8; ++i) {
    CHECK(reset.due(base + i * 80U));
    CHECK(!reset.due(base + i * 80U + 79U));
    CHECK(reset.remaining() == 7 - i);
  }
  CHECK(!reset.due(base + 10000U));
  reset.start(0);
  CHECK(reset.due(0));
  CHECK(reset.due(10000)); // Delayed loop sends one pair, never a catch-up flood.
  CHECK(!reset.due(10001));
  CHECK(reset.remaining() == 6);

  CHECK(zona::progressPixels(0, 3000) == 0);
  CHECK(zona::progressPixels(1499, 3000) == 5);
  CHECK(zona::progressPixels(1500, 3000) == 6);
  CHECK(zona::progressPixels(3000, 3000) == 12);
  CHECK(zona::progressPixels(UINT32_MAX, 3000) == 12);
  CHECK(zona::progressPixels(100, 0) == 0);
  zona::RingFrame f = zona::ownerFrame(1);
  CHECK(f.blue == 12 && f.red == 0);
  f = zona::ownerFrame(2);
  CHECK(f.blue == 0 && f.red == 12);
  f = zona::ownerFrame(0);
  CHECK(f.blue == 0 && f.red == 0);
  f = zona::captureFrame(1, 2, 1500, 3000);
  CHECK(f.blue == 12 && f.red == 6);
  f = zona::captureFrame(2, 1, 1500, 3000);
  CHECK(f.blue == 6 && f.red == 12);
  for (uint32_t ms = 0; ms <= 4000; ++ms) {
    f = zona::captureFrame(1, 2, ms, 3000);
    CHECK(f.blue == 12 && f.red <= 12);
  }
  const uint8_t pins[] = {hw::OLED_SDA, hw::OLED_SCL, hw::BUTTON_NEXT,
    hw::BUTTON_SELECT, hw::BUTTON_BACK, hw::SIREN_GATE, hw::BLUE_RING_DATA, hw::RED_RING_DATA};
  for (unsigned i = 0; i < sizeof(pins); ++i)
    for (unsigned j = i + 1; j < sizeof(pins); ++j) CHECK(pins[i] != pins[j]);
  CHECK(hw::SIREN_GATE == 18);
  CHECK(hw::PIXELS_PER_RING == 12);
  CHECK(hw::PIXEL_BRIGHTNESS == 32);
  CHECK(sizeof(zona::BaseMessage) == 28);
  printf("PASS V2: %u verificacoes de bases, countdown, cancelamento, reset, rollover, aneis e GPIOs\n", checks);
  return 0;
}
