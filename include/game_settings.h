#pragma once
#include "game_logic.h"

namespace zona {
enum class Screen : uint8_t { Menu, Configure, Waiting, Playing, Results, SirenTest, RingTest, Fatal };

inline uint32_t startDelayRemaining(const Settings &s, uint32_t since, uint32_t now) {
  const uint32_t duration = uint32_t(s.startDelaySeconds) * 1000U;
  const uint32_t elapsed = uint32_t(now - since);
  return elapsed >= duration ? 0 : duration - elapsed;
}
enum class Field : uint8_t { Match, Attack, Defense, Objective, StartMode, Delay };
inline const char *modeName(Mode mode) {
  switch (mode) {
    case Mode::Dominacao: return "DOMINACAO";
    case Mode::Bomba: return "BOMBA";
    case Mode::Conquista: return "CONQUISTA";
    default: return "SABOTAGEM";
  }
}
inline const char *fieldName(Field field, Mode mode) {
  switch (field) {
    case Field::Match: return "TEMPO DA PARTIDA";
    case Field::Attack:
      return mode == Mode::Bomba ? "TEMPO PARA ARMAR" :
             mode == Mode::Conquista ? "TEMPO DE CAPTURA" : "TEMPO PARA ATIVAR";
    case Field::Defense: return mode == Mode::Bomba ? "TEMPO DE DESARME" : "TEMPO P/ INTERROMPER";
    case Field::Objective: return mode == Mode::Bomba ? "ATE DETONACAO" : "CONTAGEM SABOTAGEM";
    case Field::StartMode: return "INICIO DA PARTIDA";
    default: return "ESPERA PARA INICIAR";
  }
}
inline bool advanceField(Field &field, Mode mode, const Settings &settings) {
  switch (field) {
    case Field::Match: field = mode == Mode::Dominacao ? Field::StartMode : Field::Attack; break;
    case Field::Attack: field = mode == Mode::Conquista ? Field::StartMode : Field::Defense; break;
    case Field::Defense: field = Field::Objective; break;
    case Field::Objective: field = Field::StartMode; break;
    case Field::StartMode:
      if (settings.remoteStart) return false;
      field = Field::Delay;
      break;
    case Field::Delay: return false;
  }
  return true;
}
inline void incrementField(Field field, Settings &settings) {
  switch (field) {
    case Field::Match:
      settings.matchMinutes += 5;
      if (settings.matchMinutes > 120) settings.matchMinutes = 5;
      break;
    case Field::Attack:
      if (++settings.attackSeconds > 30) settings.attackSeconds = 1;
      break;
    case Field::Defense:
      if (++settings.defenseSeconds > 30) settings.defenseSeconds = 1;
      break;
    case Field::Objective:
      settings.objectiveSeconds += 5;
      if (settings.objectiveSeconds > 600) settings.objectiveSeconds = 5;
      break;
    case Field::StartMode: settings.remoteStart = !settings.remoteStart; break;
    case Field::Delay:
      settings.startDelaySeconds += 15;
      if (settings.startDelaySeconds > 300) settings.startDelaySeconds = 0;
      break;
  }
}
}  // namespace zona
