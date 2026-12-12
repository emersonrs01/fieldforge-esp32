#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>

// Teste isolado: nao altera os pinos do projeto principal V2.
constexpr uint8_t BLUE_DATA = 22;
constexpr uint8_t RED_DATA = 23;
constexpr uint8_t PIXELS = 12;
constexpr uint8_t BRIGHTNESS = 16; // 0..255. Comecar com brilho baixo.
constexpr uint8_t SDA_PIN = 21;
constexpr uint8_t SCL_PIN = 19;
constexpr uint8_t SIREN_PIN = 18; // Mantido em LOW durante todo o teste.
constexpr uint32_t DEBOUNCE_MS = 30;
constexpr uint32_t PIXEL_MS = 120;
constexpr uint32_t HOLD_MS = 1000;

Adafruit_NeoPixel blue(PIXELS, BLUE_DATA, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel red(PIXELS, RED_DATA, NEO_GRB + NEO_KHZ800);
// Transferencia da tela a 400kHz para reduzir pausas na leitura dos botoes.
Adafruit_SSD1306 oled(128, 64, &Wire, -1, 400000, 100000);
struct Button {
  uint8_t pin;
  const char *name;
  bool rawPressed = false;
  bool pressed = false;
  uint32_t changedAt = 0;
  uint32_t presses = 0;
};
Button buttons[] = {{32, "AZUL"}, {33, "VERMELHO"}, {25, "VOLTAR"}};
bool oledReady = false;
bool blueOn = false;
bool redOn = false;
bool autoActive = false;
uint8_t autoStep = 0;
uint32_t autoChangedAt = 0;
uint32_t lastDisplay = 0;

void renderManual() {
  blue.fill(blueOn ? blue.Color(0, 0, 255) : 0);
  red.fill(redOn ? red.Color(255, 0, 0) : 0);
  blue.show();
  red.show();
}

void status(uint32_t now) {
  if (autoActive) {
    Serial.printf("[%lu ms] Modo=AUTO | pixels comandados=%u/24 (padrao progressivo)\n",
                  static_cast<unsigned long>(now), autoStep);
  } else {
    Serial.printf("[%lu ms] Modo=MANUAL | Anel azul=%s | vermelho=%s\n",
                  static_cast<unsigned long>(now), blueOn ? "LIGADO" : "DESLIGADO",
                  redOn ? "LIGADO" : "DESLIGADO");
  }
  for (const Button &b : buttons)
    Serial.printf("  %s GPIO%u: %s | apertos=%lu\n", b.name, b.pin,
                  b.pressed ? "PRESSIONADO" : "SOLTO", static_cast<unsigned long>(b.presses));
}

void cancelAuto() {
  if (!autoActive) return;
  autoActive = false;
  blueOn = redOn = false;
}

void action(uint8_t index, uint32_t now) {
  // Ao interromper a varredura, substituir o padrao parcial por estado manual.
  cancelAuto();
  if (index == 0) blueOn = !blueOn;
  else if (index == 1) redOn = !redOn;
  else blueOn = redOn = false;
  renderManual();
  status(now);
}

void startAuto(uint32_t now) {
  blueOn = redOn = false;
  autoStep = 0;
  autoChangedAt = now;
  autoActive = true;
  renderManual();
  Serial.printf("[%lu ms] AUTO: acender 12 pixels azuis, depois 12 vermelhos; manter 1s e apagar.\n",
                static_cast<unsigned long>(now));
}

void updateAuto(uint32_t now) {
  if (!autoActive) return;
  if (autoStep < PIXELS * 2) {
    if (static_cast<uint32_t>(now - autoChangedAt) < PIXEL_MS) return;
    autoChangedAt = now;
    if (autoStep < PIXELS) {
      blue.setPixelColor(autoStep, blue.Color(0, 0, 255));
      blue.show();
      Serial.printf("[%lu ms] AUTO azul: pixel %u/12\n", static_cast<unsigned long>(now), autoStep + 1);
    } else {
      const uint8_t index = autoStep - PIXELS;
      red.setPixelColor(index, red.Color(255, 0, 0));
      red.show();
      Serial.printf("[%lu ms] AUTO vermelho: pixel %u/12\n", static_cast<unsigned long>(now), index + 1);
    }
    ++autoStep;
    if (autoStep == PIXELS * 2) blueOn = redOn = true;
  } else if (static_cast<uint32_t>(now - autoChangedAt) >= HOLD_MS) {
    cancelAuto();
    renderManual();
    Serial.printf("[%lu ms] AUTO concluido: ambos os aneis comandados DESLIGADOS.\n", static_cast<unsigned long>(now));
  }
}

void readButtons(uint32_t now) {
  for (uint8_t i = 0; i < 3; ++i) {
    Button &b = buttons[i];
    const bool pressed = digitalRead(b.pin) == LOW;
    if (pressed != b.rawPressed) {
      b.rawPressed = pressed;
      b.changedAt = now;
    }
    if (b.pressed == b.rawPressed || static_cast<uint32_t>(now - b.changedAt) < DEBOUNCE_MS) continue;
    b.pressed = b.rawPressed;
    if (b.pressed) ++b.presses;
    Serial.printf("[%lu ms] BOTAO %s GPIO%u: %s | apertos=%lu\n",
                  static_cast<unsigned long>(now), b.name, b.pin,
                  b.pressed ? "PRESSIONADO" : "SOLTO", static_cast<unsigned long>(b.presses));
    if (b.pressed) action(i, now);
  }
}

void setupOled() {
  if (!Wire.begin(SDA_PIN, SCL_PIN, 100000)) {
    Serial.println("I2C nao iniciou; teste continua pela Serial e LEDs.");
    return;
  }
  Wire.setTimeOut(50);
  for (uint8_t address : {0x3C, 0x3D}) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() != 0) continue;
    oledReady = oled.begin(SSD1306_SWITCHCAPVCC, address, true, false);
    if (oledReady) {
      oled.setTextSize(1);
      oled.setTextColor(SSD1306_WHITE);
      oled.setTextWrap(false);
      Serial.printf("OLED iniciado em 0x%02X (SDA21/SCL19).\n", address);
    }
    break;
  }
  if (!oledReady) Serial.println("OLED indisponivel; teste continua pela Serial e LEDs.");
}

void showDisplay(uint32_t now) {
  if (!oledReady || static_cast<uint32_t>(now - lastDisplay) < 150) return;
  lastDisplay = now;
  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.print("TESTE LEDS / BOTOES");
  oled.setCursor(0, 10);
  oled.print("LED azul22 verm23");
  for (uint8_t i = 0; i < 3; ++i) {
    const Button &b = buttons[i];
    oled.setCursor(0, 21 + i * 10);
    oled.printf("%s%u %s %lu", i == 0 ? "A" : i == 1 ? "V" : "B", b.pin,
                b.pressed ? "APERTO" : "SOLTO", static_cast<unsigned long>(b.presses));
  }
  oled.setCursor(0, 54);
  if (autoActive) oled.printf("AUTO pixels: %u/24", autoStep);
  else oled.printf("A:%s V:%s", blueOn ? "ON" : "OFF", redOn ? "ON" : "OFF");
  oled.display();
}

void setup() {
  // Mantem a sirene desligada enquanto os outros componentes sao testados.
  digitalWrite(SIREN_PIN, LOW);
  pinMode(SIREN_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("\nTESTE LEDS E BOTOES - ESP32-WROOM");
  Serial.println("Aneis: azul DIN=GPIO22; vermelho DIN=GPIO23; 12 LEDs GRB cada; brilho 16/255.");
  Serial.println("Botoes: azul32 e vermelho33 alternam seu anel; VOLTAR25 apaga os dois.");
  Serial.println("Um aperto = uma acao. Segurar nao repete. Filtro 30ms.");
  Serial.println("Serial: t=teste automatico; 1=azul; 2=vermelho; 0=apagar; s=estado.");
  for (Button &b : buttons) {
    pinMode(b.pin, INPUT_PULLUP);
    b.rawPressed = b.pressed = digitalRead(b.pin) == LOW;
    b.changedAt = millis();
  }
  blue.begin();
  red.begin();
  blue.setBrightness(BRIGHTNESS);
  red.setBrightness(BRIGHTNESS);
  renderManual();
  setupOled();
  status(millis());
  startAuto(millis());
}

void loop() {
  const uint32_t now = millis();
  readButtons(now);
  // Le apenas um comando por iteracao; nao aguarda uma linha inteira.
  if (Serial.available() > 0) {
    const char c = static_cast<char>(Serial.read());
    if (c == 't' || c == 'T') startAuto(now);
    else if (c == '1') action(0, now);
    else if (c == '2') action(1, now);
    else if (c == '0') action(2, now);
    else if (c == 's' || c == 'S') status(now);
  }
  updateAuto(now);
  showDisplay(now);
  delay(1);
}
