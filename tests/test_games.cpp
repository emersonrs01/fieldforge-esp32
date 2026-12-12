#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "../include/game_logic.h"
#include "../include/game_settings.h"
#include "../include/buttons.h"
#include "../include/signals.h"

using namespace zona;
static unsigned checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { \
  fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #expr); exit(1); } } while (0)

Input input(bool attack = false, bool defense = false, bool back = false) {
  Input i; i.attack = attack; i.defense = defense; i.back = back; return i;
}
Settings quick(Mode mode) {
  Settings s = Settings::defaults(mode);
  s.matchMinutes = 1; s.attackSeconds = 2; s.defenseSeconds = 2;
  s.objectiveSeconds = 5;
  return s;
}
void start(Game &game, Mode mode, uint32_t now = 0) {
  game.start(mode, quick(mode), now);
  CHECK(game.update(now, input()) == Event::None);
}
void arm(Game &g, uint32_t at = 0) {
  CHECK(g.update(at, input(true)) == Event::None);
  CHECK(g.update(at + 2000U, input(true)) == Event::Armed);
}

void testDefaultsAndConfiguration() {
  Settings d = Settings::defaults(Mode::Dominacao);
  CHECK(d.matchMinutes == 10 && d.attackSeconds == 3 && !d.remoteStart);
  CHECK(d.startDelaySeconds == 30);
  Settings b = Settings::defaults(Mode::Bomba);
  CHECK(b.attackSeconds == 5 && b.defenseSeconds == 5 && b.objectiveSeconds == 45);
  CHECK(Settings::defaults(Mode::Conquista).attackSeconds == 3);
  CHECK(Settings::defaults(Mode::Sabotagem).objectiveSeconds == 60);
  d.remoteStart = true;  // Exercise the optional radio configuration path.
  Field f = Field::Match;
  CHECK(advanceField(f, Mode::Dominacao, d) && f == Field::StartMode);
  CHECK(!advanceField(f, Mode::Dominacao, d));
  d.remoteStart = false; f = Field::StartMode;
  CHECK(advanceField(f, Mode::Dominacao, d) && f == Field::Delay);
  CHECK(!advanceField(f, Mode::Dominacao, d));
  f = Field::Match;
  const Field expected[] = {Field::Attack, Field::Defense, Field::Objective, Field::StartMode};
  for (Field next : expected) { CHECK(advanceField(f, Mode::Bomba, b)); CHECK(f == next); }
  f = Field::Attack;
  CHECK(advanceField(f, Mode::Conquista, d) && f == Field::StartMode);
  CHECK(startDelayRemaining(d, 0, 0) == 30000);
  CHECK(startDelayRemaining(d, 0, 29999) == 1);
  CHECK(startDelayRemaining(d, 0, 30000) == 0);
  CHECK(startDelayRemaining(d, UINT32_MAX - 100U, uint32_t(UINT32_MAX - 100U + 30000U)) == 0);
  d.startDelaySeconds = 0; CHECK(startDelayRemaining(d, 0, 0) == 0);
  d.matchMinutes = 120; incrementField(Field::Match, d); CHECK(d.matchMinutes == 5);
  d.attackSeconds = 30; incrementField(Field::Attack, d); CHECK(d.attackSeconds == 1);
  d.defenseSeconds = 30; incrementField(Field::Defense, d); CHECK(d.defenseSeconds == 1);
  d.objectiveSeconds = 600; incrementField(Field::Objective, d); CHECK(d.objectiveSeconds == 5);
  d.startDelaySeconds = 300; incrementField(Field::Delay, d); CHECK(d.startDelaySeconds == 0);
}

void testDomination() {
  Game g; start(g, Mode::Dominacao);
  g.update(1000, input(true));
  CHECK(g.update(3999, input(true)) == Event::None);
  CHECK(g.update(4000, input(true)) == Event::Captured);
  CHECK(g.owner() == 1 && g.blueMs() == 0);
  g.update(5000, input());  // Release gate.
  g.update(6000, input(false, true));
  CHECK(g.update(9000, input(false, true)) == Event::Captured);
  CHECK(g.blueMs() == 5000 && g.owner() == 2);
  g.update(10000, input());
  CHECK(g.update(70000, input()) == Event::TimeExpired);
  CHECK(g.redMs() == 51000 && g.blueMs() == 5000);
  CHECK(g.result() == Result::Red);
  g.update(90000, input(true));
  CHECK(g.redMs() == 51000 && !g.running());
}

void testDominationLimitAndDraw() {
  Game g;
  Settings s = Settings::defaults(Mode::Dominacao);
  s.matchMinutes = 120;
  g.start(Mode::Dominacao, s, 0); g.update(0, input());
  g.update(0, input(true)); g.update(3000, input(true));
  CHECK(g.update(7205000, input()) == Event::TimeExpired);
  CHECK(g.blueMs() == 7197000 && g.redMs() == 0);
  start(g, Mode::Dominacao);
  CHECK(g.update(60000, input()) == Event::TimeExpired);
  CHECK(g.result() == Result::Draw);
  // Capture completion ties with the end: rejected.
  start(g, Mode::Dominacao);
  g.update(57000, input(true));
  CHECK(g.update(60000, input(true)) == Event::TimeExpired);
  CHECK(g.owner() == 0 && g.result() == Result::Draw);
}

void testConquest() {
  Game g; start(g, Mode::Conquista);
  g.update(0, input(true));
  g.update(1900, input());  // Interrupted; restart from zero.
  g.update(2000, input(true));
  CHECK(g.update(3999, input(true)) == Event::None);
  CHECK(g.update(4000, input(true)) == Event::Conquered);
  CHECK(g.result() == Result::Blue && !g.running());
  CHECK(g.update(5000, input(false, true)) == Event::None);
  CHECK(g.result() == Result::Blue);
  start(g, Mode::Conquista);
  g.update(0, input(false, true));
  CHECK(g.update(3000, input(false, true)) == Event::None);
  CHECK(!g.objectiveActive());
  g.update(58000, input(true));
  CHECK(g.update(60000, input(true)) == Event::TimeExpired);
  CHECK(g.result() == Result::Red);
}

void testBombInterruptionsAndReleaseGate() {
  Game g; start(g, Mode::Bomba);
  g.update(0, input(false, true)); // Cannot defuse before arming.
  CHECK(g.update(3000, input(false, true)) == Event::None);
  g.update(4000, input(true));
  g.update(5900, input()); // Cancel arm.
  g.update(6000, input(true));
  CHECK(g.update(7999, input(true)) == Event::None);
  CHECK(g.update(8000, input(true)) == Event::Armed);
  // Switching directly to defense without releasing all buttons cannot defuse.
  g.update(8001, input(false, true));
  CHECK(g.update(10001, input(false, true)) == Event::None);
  CHECK(g.objectiveActive());
  g.update(10010, input());
  g.update(10020, input(false, true));
  g.update(11000, input()); // Cancel defuse.
  g.update(11010, input(false, true));
  CHECK(g.update(12999, input(false, true)) == Event::None);
  CHECK(g.update(13000, input(false, true)) == Event::Detonated);
  CHECK(g.result() == Result::Blue);
}

void testBombDefuseAndDeadlines() {
  Game g; start(g, Mode::Bomba); arm(g);
  g.update(2001, input());
  g.update(2100, input(false, true));
  CHECK(g.update(4100, input(false, true)) == Event::Disarmed);
  CHECK(g.result() == Result::Red);
  CHECK(g.update(9000, input(true)) == Event::None);
  start(g, Mode::Bomba);
  g.update(58000, input(true));
  CHECK(g.update(60000, input(true)) == Event::TimeExpired);
  CHECK(!g.objectiveActive() && g.result() == Result::Red);
  start(g, Mode::Bomba); arm(g, 57000);
  CHECK(g.update(60000, input()) == Event::None && g.running());
  CHECK(g.matchRemaining(60000) == 0);
  CHECK(g.update(64000, input()) == Event::Detonated);
  CHECK(g.result() == Result::Blue);
  // Detonation wins when a defuse would complete at exactly the same instant.
  start(g, Mode::Bomba); arm(g);
  g.update(2001, input()); g.update(5000, input(false, true));
  CHECK(g.update(7000, input(false, true)) == Event::Detonated);
  CHECK(g.result() == Result::Blue);
}

void testSabotageRestartAndOvertime() {
  Game g; start(g, Mode::Sabotagem);
  g.update(0, input(true));
  CHECK(g.update(2000, input(true)) == Event::SabotageOn);
  g.update(2001, input());
  g.update(2100, input(false, true));
  g.update(3000, input());  // Interrupted defender action.
  g.update(3100, input(false, true));
  CHECK(g.update(5100, input(false, true)) == Event::SabotageOff);
  CHECK(g.running() && !g.objectiveActive());
  g.update(5101, input());
  g.update(5200, input(true));
  CHECK(g.update(7200, input(true)) == Event::SabotageOn);
  CHECK(g.objectiveRemaining(7200) == 5000);
  CHECK(g.update(12200, input()) == Event::SabotageComplete);
  CHECK(g.result() == Result::Blue);
  // Overtime can be stopped, but cannot be activated again.
  start(g, Mode::Sabotagem);
  g.update(57000, input(true)); g.update(59000, input(true));
  g.update(59001, input());
  g.update(59500, input(false, true));
  CHECK(g.update(61500, input(false, true)) == Event::SabotageOff);
  CHECK(g.result() == Result::Red && !g.running());
  CHECK(g.update(66000, input(true)) == Event::None);
}

void testSabotageDeadlinesAndAbortedActivation() {
  Game g; start(g, Mode::Sabotagem);
  g.update(0, input(true)); g.update(1900, input());
  g.update(2000, input(true));
  CHECK(g.update(3999, input(true)) == Event::None);
  CHECK(g.update(4000, input(true)) == Event::SabotageOn);
  g.update(4001, input()); g.update(7000, input(false, true));
  CHECK(g.update(9000, input(false, true)) == Event::SabotageComplete);
  CHECK(g.result() == Result::Blue);
  start(g, Mode::Sabotagem);
  g.update(58000, input(true));
  CHECK(g.update(60000, input(true)) == Event::TimeExpired);
  CHECK(g.result() == Result::Red);
  start(g, Mode::Sabotagem);
  CHECK(g.update(60000, input()) == Event::TimeExpired);
  // Overtime sabotage can finish successfully.
  start(g, Mode::Sabotagem);
  g.update(57000, input(true)); g.update(59000, input(true));
  CHECK(g.update(60000, input()) == Event::None);
  CHECK(g.update(64000, input()) == Event::SabotageComplete);
}

void testConflictsAdminAndNewRounds() {
  Game g; start(g, Mode::Conquista);
  g.update(0, input(true, true));
  CHECK(g.update(4000, input(true, true)) == Event::None);
  g.update(4100, input(true));
  g.update(5000, input(false, false, true));
  g.update(7000, input()); // Cancel administrator action.
  g.update(7100, input(false, false, true));
  CHECK(g.update(12099, input(false, false, true)) == Event::None);
  CHECK(g.update(12100, input(false, false, true)) == Event::Aborted);
  CHECK(g.result() == Result::Cancelled);
  start(g, Mode::Conquista);
  CHECK(g.result() == Result::None && g.running() && g.owner() == 0);
  // A held player button at start must first be released.
  g.start(Mode::Conquista, quick(Mode::Conquista), 0);
  g.update(0, input(true));
  CHECK(g.update(3000, input(true)) == Event::None);
  g.update(3100, input()); g.update(3200, input(true));
  CHECK(g.update(5200, input(true)) == Event::Conquered);
  start(g, Mode::Dominacao);
  g.update(0, input(true)); g.update(3000, input(true));
  g.update(3001, input()); g.update(4000, input(false, false, true));
  CHECK(g.update(9000, input(false, false, true)) == Event::Aborted);
  CHECK(g.blueMs() == 6000 && g.result() == Result::Blue);
}

void testRollover() {
  uint32_t base = UINT32_MAX - 1000U;
  Game g; start(g, Mode::Bomba, base);
  arm(g, base);
  CHECK(g.objectiveRemaining(base + 2000U) == 5000);
  CHECK(g.update(base + 7000U, input()) == Event::Detonated);
  start(g, Mode::Dominacao, base);
  g.update(base, input(true)); g.update(base + 3000U, input(true));
  CHECK(g.update(base + 60001U, input()) == Event::TimeExpired);
  CHECK(g.blueMs() == 57000);
  Hold h;
  CHECK(!h.update(true, base, 2000));
  CHECK(h.update(true, base + 2000U, 2000));
}

void testDebounce() {
  DebouncedButton b; b.begin(false, 0);
  b.update(true, 1); b.update(false, 10); b.update(true, 20);
  b.update(true, 49); CHECK(!b.pressed() && !b.down());
  b.update(true, 50); CHECK(b.pressed() && b.down());
  b.update(true, 100); CHECK(!b.pressed() && b.down());
  b.update(false, 101); b.update(false, 131);
  CHECK(b.released() && !b.down());
  b.begin(true, 0); b.update(true, 100);
  CHECK(!b.down() && !b.pressed());
  b.update(false, 101); b.update(false, 131);
  b.update(true, 132); b.update(true, 162);
  CHECK(b.down() && b.pressed());
  uint32_t base = UINT32_MAX - 10U;
  b.begin(false, base); b.update(true, base);
  b.update(true, base + 30U);
  CHECK(b.pressed());
}

void testSoundScheduling() {
  SoundPattern sound; uint16_t duration = 0;
  sound.event(Mode::Bomba, Event::Armed, false, 0);
  CHECK(sound.poll(0, duration) && duration == 250);
  CHECK(!sound.poll(449, duration));
  CHECK(sound.poll(450, duration) && duration == 250);
  CHECK(!sound.poll(900, duration) && !sound.busy());
  sound.event(Mode::Bomba, Event::Detonated, true, 1000);
  CHECK(sound.poll(1000, duration) && duration == 3000);
  CHECK(!sound.poll(4199, duration));
  CHECK(sound.poll(4200, duration) && duration == 1000);
  sound.clear(); CHECK(!sound.poll(10000, duration));
  uint32_t base = UINT32_MAX - 100U;
  sound.event(Mode::Bomba, Event::Armed, false, base);
  CHECK(sound.poll(base, duration));
  CHECK(sound.poll(base + 450U, duration) && duration == 250);
}

void testRandomizedInvariants() {
  uint32_t random = 12345U;
  for (int m = 0; m < 4; ++m) {
    for (int round = 0; round < 50; ++round) {
      Game g;
      uint32_t now = UINT32_MAX - 30000U;
      start(g, static_cast<Mode>(m), now);
      bool ended = false;
      Result result = Result::None;
      for (int step = 0; step < 1000; ++step) {
        random = random * 1664525U + 1013904223U;
        now += (random % 1000U) + 1U;
        Input i = input((random & 7U) == 0, (random & 24U) == 0, (random & 63U) == 0);
        g.update(now, i);
        CHECK(g.blueMs() + g.redMs() <= 60000U);
        if (ended) CHECK(!g.running() && g.result() == result);
        if (!g.running()) { ended = true; result = g.result(); }
      }
      CHECK(ended);
    }
  }
}

int main() {
  testDefaultsAndConfiguration();
  testDomination();
  testDominationLimitAndDraw();
  testConquest();
  testBombInterruptionsAndReleaseGate();
  testBombDefuseAndDeadlines();
  testSabotageRestartAndOvertime();
  testSabotageDeadlinesAndAbortedActivation();
  testConflictsAdminAndNewRounds();
  testRollover();
  testDebounce();
  testSoundScheduling();
  testRandomizedInvariants();
  printf("PASS: 13 grupos, %u verificacoes\n", checks);
  return 0;
}
