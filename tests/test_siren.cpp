#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/siren_control.h"

static unsigned checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { \
  fprintf(stderr, "FAIL siren line %d: %s\n", __LINE__, #expr); exit(1); } } while (0)

int main() {
  SirenTimer timer;
  CHECK(!timer.active());
  timer.request(100, 5000);
  CHECK(timer.active());
  CHECK(!timer.expired(5099));
  CHECK(timer.expired(5100));
  CHECK(timer.elapsed(5100) == 5000);
  timer.stop();
  CHECK(!timer.active() && !timer.expired(6000));
  CHECK(timer.elapsed(6000) == 0);
  // A later request supersedes the previous deadline; HIGH remains continuous.
  timer.request(100, 1000);
  timer.request(800, 5000);
  CHECK(!timer.expired(1100));
  CHECK(timer.elapsed(1100) == 300);
  CHECK(timer.highSpan(1100) == 1000);
  CHECK(timer.expired(5800));
  // A shorter request intentionally shortens the current pulse (logged as REPLACED).
  timer.request(900, 100);
  CHECK(!timer.expired(999));
  CHECK(timer.expired(1000));
  timer.request(1000, 0);
  CHECK(!timer.active());
  // Rollover: the old now >= deadline implementation would expire immediately.
  uint32_t base = UINT32_MAX - 1000U;
  timer.request(base, 5000);
  CHECK(!timer.expired(base));
  CHECK(!timer.expired(base + 4999U));
  CHECK(timer.expired(base + 5000U));
  CHECK(timer.elapsed(base + 5000U) == 5000);
  timer.request(base + 5100U, 1000);
  CHECK(!timer.expired(base + 5100U));
  CHECK(timer.expired(base + 6100U));
  timer.stop();

  SirenCycle cycle;
  CHECK(!cycle.enabled());
  CHECK(cycle.update(1000) == TestEdge::None);
  cycle.start(1000);
  CHECK(cycle.enabled() && cycle.high());
  CHECK(cycle.update(5999) == TestEdge::None);
  CHECK(cycle.update(6000) == TestEdge::Low && !cycle.high());
  CHECK(cycle.update(10999) == TestEdge::None);
  CHECK(cycle.update(11000) == TestEdge::High && cycle.high());
  cycle.stop();
  CHECK(!cycle.enabled() && !cycle.high());
  CHECK(cycle.update(20000) == TestEdge::None);
  cycle.start(base);
  CHECK(cycle.update(base + 5000U) == TestEdge::Low);
  CHECK(cycle.update(base + 10000U) == TestEdge::High);
  // Long delays produce one edge, never a burst of catch-up pulses.
  CHECK(cycle.update(base + 35000U) == TestEdge::Low);
  CHECK(cycle.update(base + 35001U) == TestEdge::None);
  cycle.stop();
  cycle.start(0);
  for (uint32_t i = 1; i <= 100; ++i) {
    CHECK(cycle.update(i * 5000U - 1U) == TestEdge::None);
    CHECK(cycle.update(i * 5000U) == (i % 2 ? TestEdge::Low : TestEdge::High));
  }
  CHECK(cycle.enabled());
  printf("PASS sirene: %u verificacoes (prazos, substituicoes, zero, rollover, ciclos e cancelamento)\n", checks);
  return 0;
}
