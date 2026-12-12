#include <Arduino.h>
#include <Wire.h>
#include <esp_system.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "buttons.h"
#include "game_logic.h"
#include "game_settings.h"
#include "signals.h"
#include "base_radio.h"
#include "local_outputs.h"
#include "hardware_config.h"

#define SDA_PIN hw::OLED_SDA
#define SCL_PIN hw::OLED_SCL
#define BTN_NEXT hw::BUTTON_NEXT
#define BTN_SELECT hw::BUTTON_SELECT
#define BTN_BACK hw::BUTTON_BACK
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

using zona::Mode;
using zona::Event;
using zona::Result;
using zona::Field;
using zona::Settings;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
BaseRadio bases;
LocalOutputs outputs;
uint8_t outputTeam = 0;
SoundPattern sounds;
DebouncedButton nextButton, selectButton, backButton;
zona::Game game;

using zona::Screen;
Screen screen = Screen::Menu;
Mode selectedMode = Mode::Dominacao;
Settings settings;
Field field = Field::Match;
uint8_t menuIndex = 0;
const uint8_t totalMenu = 6;
const char *const menuItems[totalMenu] = {
  "DOMINACAO", "BOMBA", "CONQUISTA", "SABOTAGEM", "TESTAR SIRENE", "TESTAR ANEIS"
};
bool screenGate = true;
bool configRadioError = false;
bool displayReady = false;
uint32_t screenSince = 0, lastDisplay = 0;
Event lastEvent = Event::None;
SirenCycle testCycle;

void setTeam(uint8_t team, uint32_t) {
  outputTeam = team <= 2 ? team : 0;
}

const char *nomeEquipe(uint8_t team) {
  return team == 1 ? "AZUL" : team == 2 ? "VERMELHO" : "NEUTRO";
}

void formatarTempo(uint32_t ms, char *buffer, size_t size, bool roundUp = false) {
  uint32_t seconds = (ms + (roundUp ? 999U : 0U)) / 1000U;
  snprintf(buffer, size, "%02lu:%02lu", (unsigned long)(seconds / 60U),
           (unsigned long)(seconds % 60U));
}

void enterScreen(zona::Screen target, uint32_t now) {
  screen = target;
  screenSince = now;
  screenGate = true;
  lastDisplay = now - 100U;
}

void requestSiren(uint16_t duration, const char *origin) {
  static const char *const screens[] = {
    "MENU", "CONFIGURE", "WAITING", "PLAYING", "RESULTS", "SIREN_TEST", "RING_TEST", "FATAL"
  };
  Serial.printf("[%lu] SIRENE_PLAN origin=%s mode=%s screen=%s event=%u game_running=%u objective_active=%u owner=%u duration_ms=%u\n",
    (unsigned long)millis(), origin, zona::modeName(selectedMode), screens[unsigned(screen)],
    unsigned(lastEvent), unsigned(game.running()), unsigned(game.running() && game.objectiveActive()),
    unsigned(game.running() ? game.owner() : 0), unsigned(duration));
  outputs.siren(duration, origin);
}

void cancelSoundPattern(const char *reason) {
  if (sounds.busy()) {
    Serial.printf("[%lu] SIRENE_PATTERN_CANCEL previous_origin=%s reason=%s mode=%s\n",
      (unsigned long)millis(), sounds.origin(), reason, zona::modeName(selectedMode));
  }
  sounds.clear();
}

void enterMenu(uint32_t now) {
  bases.waitForStart(false, now);
  testCycle.stop();
  requestSiren(0, "ENTER_MENU");
  cancelSoundPattern("ENTER_MENU_OR_WAIT");
  setTeam(0, now);
  enterScreen(displayReady ? Screen::Menu : Screen::Fatal, now);
}

void startWaiting(uint32_t now) {
  cancelSoundPattern("ENTER_MENU_OR_WAIT");
  setTeam(0, now);
  bases.waitForStart(settings.remoteStart, now);
  if (settings.remoteStart) sounds.ready(now);
  enterScreen(Screen::Waiting, now);
}

void startGame(uint32_t now) {
  bases.waitForStart(false, now);
  cancelSoundPattern("START_GAME");

  setTeam(0, now);
  game.start(selectedMode, settings, now);
  lastEvent = Event::None;
  enterScreen(Screen::Playing, now);
  if (settings.remoteStart) requestSiren(5000, "START_BASES_LOCAL");
  else sounds.start(now);
}

void handleGame(uint32_t now, const zona::Input &input) {
  Event event = game.update(now, input);
  if (event == Event::None) return;
  lastEvent = event;
  Serial.printf("[%lu] SIRENE_EVENT_SCHEDULE mode=%s event=%u finished=%u\n",
    (unsigned long)now, zona::modeName(selectedMode), unsigned(event), unsigned(!game.running()));
  sounds.event(selectedMode, event, !game.running(), now);
  if (game.running()) {
    setTeam(game.owner(), now);
  } else {
    uint8_t winner = game.result() == Result::Blue ? 1 :
                     game.result() == Result::Red ? 2 : 0;
    setTeam(winner, now);
    enterScreen(Screen::Results, now);
  }
}

void updateInterface(uint32_t now, const zona::Input &input) {
  if (screen == Screen::Playing) {
    handleGame(now, input);
    return;
  }
  bool gated = screenGate;
  if (screenGate && input.released()) screenGate = false;
  // Timers and remote START continue even while a button is held.
  if (screen == Screen::Waiting) {
    if (!gated && backButton.pressed() && !input.attack && !input.defense) {
      enterMenu(now);
      return;
    }
    if ((settings.remoteStart && bases.takeStart()) ||
        (!settings.remoteStart && zona::startDelayRemaining(settings, screenSince, now) == 0)) {
      startGame(now);
    }
    return;
  }
  if (screen == Screen::SirenTest || screen == Screen::RingTest) {
    if (!gated && backButton.pressed() && !input.attack && !input.defense) {
      enterMenu(now);
      return;
    }
    if (screen == Screen::SirenTest) {
      TestEdge edge = testCycle.update(now);
      if (edge == TestEdge::Low) requestSiren(0, "ADMIN_TEST_OFF");
      if (edge == TestEdge::High) {
        requestSiren(5000, "ADMIN_TEST_ON");
        testCycle.start(outputs.sirenStartedAt());
      }
    }
    return;
  }
  if (gated) return;
  // Ignore concurrent menu presses instead of running two commands in one loop.
  uint8_t downCount = uint8_t(input.attack) + uint8_t(input.defense) + uint8_t(input.back);
  if (downCount > 1) { screenGate = true; return; }
  if (screen == Screen::Menu) {
    if (nextButton.pressed()) {
      menuIndex = (menuIndex + 1) % totalMenu;
    } else if (selectButton.pressed()) {
      if (menuIndex == 4 || menuIndex == 5) {
        cancelSoundPattern("ADMIN_TEST");
        enterScreen(menuIndex == 4 ? Screen::SirenTest : Screen::RingTest, now);
        if (menuIndex == 4) {
          requestSiren(5000, "ADMIN_TEST_ON");
          testCycle.start(outputs.sirenStartedAt());
        }
      } else {
        selectedMode = static_cast<Mode>(menuIndex);
        settings = Settings::defaults(selectedMode);
        lastEvent = Event::None;
        field = Field::Match;
        configRadioError = false;
        enterScreen(Screen::Configure, now);
      }
    }
  } else if (screen == Screen::Configure) {
    if (backButton.pressed()) {
      enterMenu(now);
    } else if (nextButton.pressed()) {
      zona::incrementField(field, settings);
      configRadioError = false;
    } else if (selectButton.pressed()) {
      if (field == Field::StartMode && settings.remoteStart && !bases.ready()) {
        configRadioError = true;
        return;
      }
      if (zona::advanceField(field, selectedMode, settings)) {
        screenGate = true;
      } else {
        startWaiting(now);
      }
    }
  } else if (screen == Screen::Results && backButton.pressed()) {
    enterMenu(now);
  }
}

void textLine(int y, const char *text, uint8_t size = 1) {
  display.setTextSize(size);
  display.setCursor(0, y);
  display.print(text);
}

void progressBar(uint32_t elapsed, uint32_t duration, int y) {
  if (elapsed > duration) elapsed = duration;
  uint16_t width = duration ? uint32_t(elapsed * 108U / duration) : 0;
  display.drawRect(9, y, 110, 10, SSD1306_WHITE);
  display.fillRect(10, y + 1, width, 8, SSD1306_WHITE);
}

void drawMenu() {
  textLine(0, "ZONA DE COMBATE");
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);
  textLine(24, menuItems[menuIndex], menuIndex >= 4 ? 1 : 2);
  char position[22];
  snprintf(position, sizeof(position), "%u/%u", menuIndex + 1, totalMenu);
  textLine(43, position);
  textLine(56, "NEXT troca OK entra");
}

void drawConfiguration() {
  textLine(0, zona::modeName(selectedMode));
  textLine(14, zona::fieldName(field, selectedMode));
  char value[22];
  const char *hint = "NEXT +1 OK confirma";
  switch (field) {
    case Field::Match:
      snprintf(value, sizeof(value), "%u MIN", settings.matchMinutes);
      hint = "NEXT +5 OK confirma";
      break;
    case Field::Attack: snprintf(value, sizeof(value), "%u SEG", settings.attackSeconds); break;
    case Field::Defense: snprintf(value, sizeof(value), "%u SEG", settings.defenseSeconds); break;
    case Field::Objective:
      snprintf(value, sizeof(value), "%u SEG", settings.objectiveSeconds);
      hint = "NEXT +5 OK confirma";
      break;
    case Field::StartMode:
      snprintf(value, sizeof(value), "%s", settings.remoteStart ? "BASES" : "TEMPORIZ.");
      hint = "NEXT troca OK pronto";
      break;
    default:
      snprintf(value, sizeof(value), "%u SEG", settings.startDelaySeconds);
      hint = "NEXT +15 OK pronto";
      break;
  }
  textLine(29, value, 2);
  textLine(48, configRadioError ? "ESP-NOW indisponivel" : hint);
  textLine(56, "BACK cancela");
}

void drawWaiting(uint32_t now) {
  textLine(0, zona::modeName(selectedMode));
  char countdown[12];
  if (settings.remoteStart) {
    if (bases.gate().counting()) {
      textLine(15, "INICIO EM");
      formatarTempo(bases.gate().remaining(now), countdown, sizeof(countdown), true);
      textLine(28, countdown, 2);
    } else {
      textLine(20, "PRONTO", 2);
    }
    char teams[22];
    snprintf(teams, sizeof(teams), "AZ:%s VM:%s",
      bases.gate().blueReady() ? "OK" : "--", bases.gate().redReady() ? "OK" : "--");
    textLine(46, teams);
  } else {
    textLine(15, "INICIO EM");
    formatarTempo(zona::startDelayRemaining(settings, screenSince, now), countdown, sizeof(countdown), true);
    textLine(28, countdown, 2);
  }
  textLine(56, "BACK cancela");
}

const char *actionLabel() {
  if (selectedMode == Mode::Dominacao) return game.candidate() == 1 ? "CAPTURANDO AZUL" : "CAPTURANDO VERMELHO";
  if (selectedMode == Mode::Conquista) return "CAPTURANDO";
  if (selectedMode == Mode::Bomba) return game.objectiveActive() ? "DESARMANDO" : "ARMANDO";
  return game.objectiveActive() ? "INTERROMPENDO" : "ATIVANDO";
}

void drawGame(uint32_t now) {
  textLine(0, zona::modeName(selectedMode));
  if (game.adminActive()) {
    textLine(17, "FINALIZAR PARTIDA?");
    progressBar(game.adminElapsed(now), 5000U, 32);
    textLine(48, "Segure BACK por 5s");
    textLine(56, "Solte para cancelar");
    return;
  }
  char timer[12];
  bool objective = game.objectiveActive();
  formatarTempo(objective ? game.objectiveRemaining(now) : game.matchRemaining(now),
                timer, sizeof(timer), true);
  textLine(13, objective ? (selectedMode == Mode::Bomba ? "DETONACAO EM" : "SABOTAGEM EM") : "TEMPO RESTANTE");
  textLine(24, timer, 2);
  if (game.candidate()) {
    char label[22];
    uint32_t duration = game.actionDuration();
    uint32_t progress = game.actionElapsed(now);
    uint32_t percent = progress >= duration ? 100U : progress * 100U / duration;
    snprintf(label, sizeof(label), "%s %lu%%", actionLabel(), (unsigned long)percent);
    // Long domination labels are shown without the percentage to fit 128px.
    textLine(43, selectedMode == Mode::Dominacao ? actionLabel() : label);
    progressBar(progress, duration, 54);
  } else if (selectedMode == Mode::Dominacao) {
    char owner[22];
    snprintf(owner, sizeof(owner), "DOMINANDO: %s", nomeEquipe(game.owner()));
    textLine(43, owner);
    textLine(56, "Segure 3s p/ capturar");
  } else if (objective) {
    char general[22], remaining[12];
    formatarTempo(game.matchRemaining(now), remaining, sizeof(remaining), true);
    snprintf(general, sizeof(general), "GERAL: %s", remaining);
    textLine(43, general);
    textLine(56, "OK: defesa BACK:5s");
  } else {
    textLine(43, selectedMode == Mode::Bomba ? "AGUARDANDO ARMACAO" :
                 selectedMode == Mode::Sabotagem ? "AGUARDANDO ATIVACAO" : "AGUARDANDO CAPTURA");
    textLine(56, "NEXT: ataque BACK:5s");
  }
}

const char *resultReason() {
  switch (lastEvent) {
    case Event::Disarmed: return "Bomba desarmada";
    case Event::Detonated: return "Detonacao simulada";
    case Event::Conquered: return "Posicao conquistada";
    case Event::SabotageComplete: return "Sabotagem concluida";
    case Event::SabotageOff: return "Sabotagem interrompida";
    case Event::Aborted: return "Fim pelo administrador";
    default: return "Tempo encerrado";
  }
}

void drawResults() {
  textLine(0, "RESULTADO FINAL");
  const char *winner = "CANCELADA";
  if (selectedMode == Mode::Dominacao) {
    winner = game.result() == Result::Blue ? "AZUL" :
             game.result() == Result::Red ? "VERMELHO" : "EMPATE";
  } else if (game.result() == Result::Blue) winner = "ATACANTES";
  else if (game.result() == Result::Red) winner = "DEFENSORES";
  textLine(18, winner, 2);
  if (selectedMode == Mode::Dominacao) {
    char blue[12], red[12], score[32];
    formatarTempo(game.blueMs(), blue, sizeof(blue));
    formatarTempo(game.redMs(), red, sizeof(red));
    snprintf(score, sizeof(score), "AZ %s VM %s", blue, red);
    textLine(43, score);
  } else {
    textLine(43, resultReason());
  }
  textLine(56, "BACK reinicia/menu");
}

void updateDisplay(uint32_t now) {
  if (!displayReady || uint32_t(now - lastDisplay) < 100U) return;
  lastDisplay = now;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(false);
  switch (screen) {
    case Screen::Menu: drawMenu(); break;
    case Screen::Configure: drawConfiguration(); break;
    case Screen::Waiting: drawWaiting(now); break;
    case Screen::Playing: drawGame(now); break;
    case Screen::Results: drawResults(); break;
    case Screen::SirenTest:
      textLine(0, "TESTE SIRENE");
      textLine(23, testCycle.high() ? "GPIO HIGH" : "GPIO LOW", 2);
      textLine(44, "5s ON / 5s OFF");
      textLine(56, "BACK interrompe");
      break;
    case Screen::RingTest:
      textLine(0, "TESTE DOS ANEIS");
      textLine(24, "AZUL / VERMELHO");
      textLine(43, "12 pixels por anel");
      textLine(56, "BACK interrompe");
      break;
    default: textLine(20, "ERRO OLED"); break;
  }
  display.display();
}

void updateRings(uint32_t now) {
  zona::RingFrame frame = zona::ownerFrame(outputTeam);
  if (screen == Screen::Waiting && settings.remoteStart) {
    if (bases.gate().counting()) {
      bool on = ((bases.gate().countdownElapsed(now) / 500U) % 2U) == 0;
      frame.blue = frame.red = on ? 12 : 0;
    } else {
      frame.blue = bases.gate().blueReady() ? 12 : 0;
      frame.red = bases.gate().redReady() ? 12 : 0;
    }
  } else if (screen == Screen::Playing && game.candidate() && !game.adminActive()) {
    frame = zona::captureFrame(game.owner(), game.candidate(), game.actionElapsed(now), game.actionDuration());
  } else if (screen == Screen::SirenTest) {
    frame.blue = frame.red = testCycle.high() ? 12 : 0;
  } else if (screen == Screen::RingTest) {
    uint8_t phase = (uint32_t(now - screenSince) / 2000U) % 4U;
    frame.blue = phase == 0 || phase == 2 ? 12 : 0;
    frame.red = phase == 1 || phase == 2 ? 12 : 0;
  } else if (screen == Screen::Fatal) {
    frame.blue = frame.red = 0;
  }
  outputs.rings(frame, now);
}

void handleSerial(uint32_t now) {
  for (uint8_t i = 0; i < 8 && Serial.available(); ++i) {
    char command = char(Serial.read());
    if (command == 'x' || command == 'X') {
      if (screen == Screen::SirenTest || screen == Screen::RingTest) enterMenu(now);
      else {
        cancelSoundPattern("SERIAL_ABORT");
        requestSiren(0, "SERIAL_ABORT");
      }
    } else if (command == 't' || command == 'T') {
      if (screen == Screen::Menu || screen == Screen::Fatal) {
        cancelSoundPattern("SERIAL_TEST");
        enterScreen(Screen::SirenTest, now);
        requestSiren(5000, "SERIAL_TEST_ON");
        testCycle.start(outputs.sirenStartedAt());
      } else Serial.println("Teste recusado: saia da partida/configuracao antes.");
    } else if (command == 'l' || command == 'L') {
      if (screen == Screen::Menu) enterScreen(Screen::RingTest, now);
    } else if (command == '?') {
      Serial.printf("[%lu] V2 STATUS screen=%u siren=%s radio_bases=%u ring_owner=%u\n",
        (unsigned long)millis(), unsigned(screen), outputs.sirenActive() ? "HIGH" : "LOW",
        unsigned(bases.ready()), outputTeam);
    }
  }
}

void setup() {
  Serial.begin(115200);
  outputs.begin();  // Safe LOW and rings off before Wi-Fi/OLED initialization.
  Serial.printf("[%lu] BOOT V2 reset_reason=%d; T=teste sirene L=aneis X=parar ?=status\n",
    (unsigned long)millis(), int(esp_reset_reason()));
  pinMode(BTN_NEXT, INPUT_PULLUP);
  pinMode(BTN_SELECT, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);
  uint32_t now = millis();
  nextButton.begin(digitalRead(BTN_NEXT) == LOW, now);
  selectButton.begin(digitalRead(BTN_SELECT) == LOW, now);
  backButton.begin(digitalRead(BTN_BACK) == LOW, now);
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setTimeOut(20);
  displayReady = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  if (!displayReady) {
    Serial.println("Falha OLED: jogos bloqueados; teste serial local continua disponivel.");
    screen = Screen::Fatal;
    return;
  }
  if (!bases.begin()) Serial.println("ESP-NOW indisponivel: inicio temporizado e sirene local disponiveis.");
  enterMenu(millis());
}

void loop() {
  uint32_t now = millis();
  outputs.update(now);
  nextButton.update(digitalRead(BTN_NEXT) == LOW, now);
  selectButton.update(digitalRead(BTN_SELECT) == LOW, now);
  backButton.update(digitalRead(BTN_BACK) == LOW, now);
  bases.update(now);
  uint8_t newReady = bases.takeNewReady();
  bool countdownBegan = bases.takeCountdownBegan();
  if (screen == Screen::Waiting && settings.remoteStart) {
    if (countdownBegan) requestSiren(1000, "BASES_COUNTDOWN");
    else if (newReady && !outputs.sirenActive()) requestSiren(400, "BASE_READY");
  }
  handleSerial(now);
  now = millis();  // Serial commands may have started a timer after the old snapshot.
  zona::Input input;
  input.attack = nextButton.down();
  input.defense = selectButton.down();
  input.back = backButton.down();
  if (screen != Screen::Fatal) updateInterface(now, input);
  uint16_t soundDuration;
  if (sounds.poll(millis(), soundDuration)) requestSiren(soundDuration, sounds.origin());
  outputs.update(millis());
  updateRings(millis());
  updateDisplay(millis());
}
