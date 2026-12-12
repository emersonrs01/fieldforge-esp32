#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Valores provisoriamente iguais aos do firmware V2. Confirmar a fiacao.
constexpr uint8_t OLED_SDA = 21;
constexpr uint8_t OLED_SCL = 19;
constexpr uint32_t I2C_HZ = 100000;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool oledReady = false;
uint8_t oledAddress = 0;
uint32_t lastFrame = 0;
uint32_t lastReport = 0;
uint32_t frames = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("\nTESTE OLED SSD1306 - 0.96 - 128x64");
  Serial.printf("SDA=GPIO%u | SCL=GPIO%u | VCC=3V3 | GND comum\n", OLED_SDA, OLED_SCL);
  if (!Wire.begin(OLED_SDA, OLED_SCL, I2C_HZ)) {
    Serial.println("ERRO: nao foi possivel iniciar o barramento I2C.");
    return;
  }
  Wire.setTimeOut(50);
  Serial.println("Buscando dispositivos I2C...");
  uint8_t devices = 0;
  for (uint8_t address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      ++devices;
      Serial.printf("Dispositivo respondeu em 0x%02X\n", address);
      if (oledAddress == 0 && (address == 0x3C || address == 0x3D)) oledAddress = address;
    }
  }
  Serial.printf("Busca finalizada: %u dispositivo(s).\n", devices);
  if (oledAddress == 0) {
    Serial.println("OLED nao encontrado em 0x3C/0x3D. Conferir VCC/GND/SDA/SCL e pressionar EN.");
    return;
  }
  // periphBegin=false preserva os pinos escolhidos em Wire.begin().
  if (!oled.begin(SSD1306_SWITCHCAPVCC, oledAddress, true, false)) {
    Serial.println("ERRO: inicializacao/alocacao do driver SSD1306 falhou.");
    return;
  }
  oledReady = true;
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setTextWrap(false);
  Serial.printf("Driver iniciado no endereco 0x%02X. Confira visualmente texto, borda e barra em movimento.\n", oledAddress);
}

void loop() {
  const uint32_t now = millis();
  if (oledReady && static_cast<uint32_t>(now - lastFrame) >= 200) {
    lastFrame = now;
    ++frames;
    oled.clearDisplay();
    oled.drawRect(0, 0, 128, 64, SSD1306_WHITE);
    oled.setCursor(5, 5);
    oled.print("TESTE OLED 0.96");
    oled.setCursor(5, 18);
    oled.printf("I2C: 0x%02X", oledAddress);
    oled.setCursor(5, 30);
    oled.printf("SDA:%u SCL:%u", OLED_SDA, OLED_SCL);
    oled.setCursor(5, 42);
    oled.printf("Tempo: %lu s", static_cast<unsigned long>(now / 1000));
    oled.drawRect(5, 54, 118, 5, SSD1306_WHITE);
    oled.fillRect(6, 55, static_cast<int16_t>(frames % 117), 3, SSD1306_WHITE);
    oled.display();
  }
  if (static_cast<uint32_t>(now - lastReport) >= 5000) {
    lastReport = now;
    if (oledReady) {
      Serial.printf("[%lu ms] Quadros enviados: %lu. Verificar imagem na tela.\n",
                    static_cast<unsigned long>(now), static_cast<unsigned long>(frames));
    } else {
      Serial.printf("[%lu ms] Tela nao inicializada. Conferir ligacoes e pressionar EN para refazer a busca.\n",
                    static_cast<unsigned long>(now));
    }
  }
  delay(1);
}
