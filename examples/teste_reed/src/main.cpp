#include <Arduino.h>

// Reed de dois terminais: GPIO 23 <-> reed <-> GND.
constexpr uint8_t REED_PIN = 23;
constexpr uint32_t DEBOUNCE_MS = 30;

int lastReading;
int stableState;
uint32_t readingChangedAt;
uint32_t closures = 0;

void reportState(uint32_t now) {
  Serial.printf("[%lu ms] GPIO23=%s | REED %s | Fechamentos: %lu\n",
                static_cast<unsigned long>(now),
                stableState == LOW ? "LOW" : "HIGH",
                stableState == LOW ? "FECHADO" : "ABERTO",
                static_cast<unsigned long>(closures));
}

void setup() {
  Serial.begin(115200);
  pinMode(REED_PIN, INPUT_PULLUP);
  lastReading = digitalRead(REED_PIN);
  stableState = lastReading;
  readingChangedAt = millis();
  Serial.println("\nTeste REED - ESP32 - GPIO23/GND - Serial 115200");
  Serial.println("Aproxime/afaste o ima. LOW = contato fechado; HIGH = aberto.");
  Serial.println("Filtro de contatos: 30 ms. Digite s para consultar o estado.");
  reportState(millis());
}

void loop() {
  const uint32_t now = millis();
  const int reading = digitalRead(REED_PIN);
  if (reading != lastReading) {
    lastReading = reading;
    readingChangedAt = now;
  }
  if (stableState != lastReading &&
      static_cast<uint32_t>(now - readingChangedAt) >= DEBOUNCE_MS) {
    stableState = lastReading;
    if (stableState == LOW) ++closures;
    reportState(now);
  }
  // Consulta manual, sem aguardar entrada nem bloquear a leitura.
  if (Serial.available() > 0) {
    const char command = static_cast<char>(Serial.read());
    if (command == 's' || command == 'S') reportState(now);
  }
  delay(1);
}
