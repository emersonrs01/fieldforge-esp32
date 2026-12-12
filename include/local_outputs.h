#pragma once
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <driver/gpio.h>
#include "hardware_config.h"
#include "siren_control.h"
#include "ring_logic.h"

class LocalOutputs {
 public:
  LocalOutputs()
    : blue_(hw::PIXELS_PER_RING, hw::BLUE_RING_DATA, NEO_GRB + NEO_KHZ800),
      red_(hw::PIXELS_PER_RING, hw::RED_RING_DATA, NEO_GRB + NEO_KHZ800) {}
  void begin() {
    // IDF preloads LOW; Arduino 3.x digitalWrite requires pinMode first.
    gpio_set_level(static_cast<gpio_num_t>(hw::SIREN_GATE), 0);
    pinMode(hw::SIREN_GATE, OUTPUT);
    stop("BOOT");
    blue_.begin(); red_.begin();
    blue_.setBrightness(hw::PIXEL_BRIGHTNESS);
    red_.setBrightness(hw::PIXEL_BRIGHTNESS);
    blue_.clear(); red_.clear();
    blue_.show(); red_.show();
    Serial.printf("[%lu] V2 OUTPUTS gate=%u rings=%u/%u count=%u brightness=%u\n",
      (unsigned long)millis(), hw::SIREN_GATE, hw::BLUE_RING_DATA, hw::RED_RING_DATA,
      hw::PIXELS_PER_RING, hw::PIXEL_BRIGHTNESS);
  }
  void siren(uint16_t duration, const char *origin) {
    uint32_t now = millis();
    Serial.printf("[%lu] SIRENE LOCAL_REQUEST origin=%s duration_ms=%u\n",
      (unsigned long)now, origin, unsigned(duration));
    if (!duration) { stop(origin); return; }
    if (timer_.active()) {
      Serial.printf("[%lu] SIRENE REPLACED origin=%s window_ms=%lu\n",
        (unsigned long)now, origin_, (unsigned long)timer_.elapsed(now));
    }
    digitalWrite(hw::SIREN_GATE, HIGH);
    now = millis();
    timer_.request(now, duration);
    origin_ = origin;
    Serial.printf("[%lu] SIRENE GPIO=%u HIGH origin=%s requested_ms=%u\n",
      (unsigned long)now, hw::SIREN_GATE, origin_, unsigned(duration));
  }
  void update(uint32_t now) {
    if (timer_.expired(now)) stop("PRAZO");
  }
  bool sirenActive() const { return timer_.active(); }
  uint32_t sirenStartedAt() const { return timer_.startedAt(); }
  void rings(zona::RingFrame frame, uint32_t now) {
    if (frame.blue > 12) frame.blue = 12;
    if (frame.red > 12) frame.red = 12;
    if (frame.blue == shown_.blue && frame.red == shown_.red) return;
    if (uint32_t(now - lastFrame_) < 33U) return;
    blue_.clear(); red_.clear();
    for (uint8_t i = 0; i < frame.blue; ++i) blue_.setPixelColor(i, blue_.Color(0, 0, 255));
    for (uint8_t i = 0; i < frame.red; ++i) red_.setPixelColor(i, red_.Color(255, 0, 0));
    blue_.show(); red_.show();
    shown_ = frame;
    lastFrame_ = now;
  }
 private:
  Adafruit_NeoPixel blue_, red_;
  SirenTimer timer_;
  zona::RingFrame shown_;
  uint32_t lastFrame_ = 0;
  const char *origin_ = "BOOT";
  void stop(const char *reason) {
    bool wasActive = timer_.active();
    digitalWrite(hw::SIREN_GATE, LOW);
    uint32_t now = millis();
    Serial.printf("[%lu] SIRENE GPIO=%u LOW was_active=%u reason=%s origin=%s requested_ms=%lu window_ms=%lu high_span_ms=%lu\n",
      (unsigned long)now, hw::SIREN_GATE, unsigned(wasActive), reason, origin_,
      (unsigned long)timer_.duration(), (unsigned long)timer_.elapsed(now),
      (unsigned long)timer_.highSpan(now));
    timer_.stop();
  }
};
