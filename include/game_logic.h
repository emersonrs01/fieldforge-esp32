#pragma once
#include <stdint.h>

namespace zona {
enum class Mode : uint8_t { Dominacao, Bomba, Conquista, Sabotagem };
enum class Result : uint8_t { None, Blue, Red, Draw, Cancelled };
enum class Event : uint8_t {
  None, Captured, Armed, Disarmed, Conquered, SabotageOn,
  SabotageOff, Detonated, SabotageComplete, TimeExpired, Aborted
};

struct Settings {
  uint16_t matchMinutes = 10;
  uint16_t attackSeconds = 5;
  uint16_t defenseSeconds = 5;
  uint16_t objectiveSeconds = 45;
  bool remoteStart = false;
  uint16_t startDelaySeconds = 30;

  static Settings defaults(Mode mode) {
    Settings s;
    if (mode == Mode::Dominacao || mode == Mode::Conquista) s.attackSeconds = 3;
    if (mode == Mode::Sabotagem) s.objectiveSeconds = 60;
    return s;
  }
  uint32_t matchMs() const { return uint32_t(matchMinutes) * 60000U; }
};
struct Input {
  bool attack = false;
  bool defense = false;
  bool back = false;
  bool released() const { return !attack && !defense && !back; }
};

// Debounce is handled before this class; all timestamps use uint32_t subtraction.
class Hold {
 public:
  void reset() { active_ = false; }
  bool update(bool down, uint32_t now, uint32_t duration) {
    if (!down) { reset(); return false; }
    if (!active_) { active_ = true; since_ = now; }
    return uint32_t(now - since_) >= duration;
  }
  uint32_t elapsed(uint32_t now) const { return active_ ? uint32_t(now - since_) : 0; }
  bool active() const { return active_; }
 private:
  bool active_ = false;
  uint32_t since_ = 0;
};

class Game {
 public:
  void start(Mode mode, const Settings &settings, uint32_t now) {
    mode_ = mode;
    settings_ = settings;
    started_ = now;
    objectiveStarted_ = now;
    lastElapsed_ = 0;
    blueMs_ = redMs_ = 0;
    owner_ = candidate_ = 0;
    objectiveActive_ = false;
    releaseGate_ = true;
    running_ = true;
    result_ = Result::None;
    action_.reset();
    admin_.reset();
  }

  Event update(uint32_t now, const Input &input) {
    if (!running_) return Event::None;
    const uint32_t elapsed = account(now);
    const bool expired = elapsed >= settings_.matchMs();

    // Deadlines win ties with player actions and administrator commands.
    if (mode_ == Mode::Dominacao && expired) {
      finish(dominationResult());
      return Event::TimeExpired;
    }
    if (objectiveActive_) {
      if (uint32_t(now - objectiveStarted_) >= objectiveDuration()) {
        finish(Result::Blue);
        return mode_ == Mode::Bomba ? Event::Detonated : Event::SabotageComplete;
      }
    } else if (expired) {
      finish(Result::Red);
      return Event::TimeExpired;
    }

    if (releaseGate_) {
      if (input.released()) releaseGate_ = false;
      return Event::None;
    }

    // BACK suspends player progress. The admin hold requires BACK alone.
    if (input.back) {
      resetAction();
      if (admin_.update(!input.attack && !input.defense, now, 5000U)) {
        finish(mode_ == Mode::Dominacao ? dominationResult() : Result::Cancelled);
        return Event::Aborted;
      }
      return Event::None;
    }
    admin_.reset();

    uint8_t candidate = 0;
    if (input.attack && !input.defense) candidate = 1;
    if (input.defense && !input.attack) candidate = 2;
    if (mode_ == Mode::Dominacao) {
      if (candidate == owner_) candidate = 0;
    } else if (objectiveActive_) {
      if (candidate != 2) candidate = 0;
    } else if (candidate != 1) {
      candidate = 0;
    }

    if (candidate != candidate_) {
      action_.reset();
      candidate_ = candidate;
    }
    const uint32_t duration = actionDuration();
    if (!action_.update(candidate != 0, now, duration)) return Event::None;

    if (mode_ == Mode::Dominacao) {
      owner_ = candidate;
      transition();
      return Event::Captured;
    }
    if (mode_ == Mode::Conquista) {
      finish(Result::Blue);
      return Event::Conquered;
    }
    if (!objectiveActive_) {
      objectiveActive_ = true;
      objectiveStarted_ = now;
      owner_ = 1;
      transition();
      return mode_ == Mode::Bomba ? Event::Armed : Event::SabotageOn;
    }
    objectiveActive_ = false;
    owner_ = 0;
    if (mode_ == Mode::Bomba) {
      finish(Result::Red);
      return Event::Disarmed;
    }
    // A stop after regulation time ends the game; no new activation is allowed.
    if (expired) finish(Result::Red);
    else transition();
    return Event::SabotageOff;
  }

  bool running() const { return running_; }
  bool objectiveActive() const { return objectiveActive_; }
  Result result() const { return result_; }
  Mode mode() const { return mode_; }
  uint8_t owner() const { return owner_; }
  uint8_t candidate() const { return candidate_; }
  uint32_t blueMs() const { return blueMs_; }
  uint32_t redMs() const { return redMs_; }
  bool adminActive() const { return admin_.active(); }
  uint32_t adminElapsed(uint32_t now) const { return admin_.elapsed(now); }
  uint32_t actionElapsed(uint32_t now) const { return action_.elapsed(now); }
  uint32_t actionDuration() const {
    if (mode_ == Mode::Dominacao) return 3000U;
    return uint32_t(objectiveActive_ ? settings_.defenseSeconds : settings_.attackSeconds) * 1000U;
  }
  uint32_t matchRemaining(uint32_t now) const {
    uint32_t elapsed = uint32_t(now - started_);
    return elapsed >= settings_.matchMs() ? 0 : settings_.matchMs() - elapsed;
  }
  uint32_t objectiveRemaining(uint32_t now) const {
    if (!objectiveActive_) return 0;
    uint32_t elapsed = uint32_t(now - objectiveStarted_);
    return elapsed >= objectiveDuration() ? 0 : objectiveDuration() - elapsed;
  }

 private:
  Mode mode_ = Mode::Dominacao;
  Settings settings_;
  Result result_ = Result::None;
  bool running_ = false, objectiveActive_ = false, releaseGate_ = true;
  uint8_t owner_ = 0, candidate_ = 0;
  uint32_t started_ = 0, objectiveStarted_ = 0, lastElapsed_ = 0;
  uint32_t blueMs_ = 0, redMs_ = 0;
  Hold action_, admin_;

  uint32_t objectiveDuration() const { return uint32_t(settings_.objectiveSeconds) * 1000U; }
  uint32_t account(uint32_t now) {
    uint32_t elapsed = uint32_t(now - started_);
    if (elapsed > settings_.matchMs()) elapsed = settings_.matchMs();
    if (mode_ == Mode::Dominacao) {
      const uint32_t delta = elapsed - lastElapsed_;
      if (owner_ == 1) blueMs_ += delta;
      if (owner_ == 2) redMs_ += delta;
    }
    lastElapsed_ = elapsed;
    return elapsed;
  }
  Result dominationResult() const {
    return blueMs_ > redMs_ ? Result::Blue : redMs_ > blueMs_ ? Result::Red : Result::Draw;
  }
  void resetAction() { action_.reset(); candidate_ = 0; }
  void transition() { resetAction(); admin_.reset(); releaseGate_ = true; }
  void finish(Result result) {
    result_ = result;
    running_ = false;
    transition();
  }
};
}  // namespace zona
