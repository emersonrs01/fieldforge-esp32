#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <atomic>
#include <string.h>
#include "hardware_config.h"
#include "base_logic.h"

// V2 never accepts SIRENE over radio: GPIO18 is controlled locally.
class BaseRadio {
 public:
  bool begin() {
    queue_ = xQueueCreateStatic(16, sizeof(Frame), queueBuffer_, &queueState_);
    if (!queue_) return false;
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    if (esp_wifi_set_protocol(WIFI_IF_STA, WIFI_PROTOCOL_LR) != ESP_OK) return false;
    if (esp_now_init() != ESP_OK) return false;
    if (!addPeer(hw::BASE1_MAC) || !addPeer(hw::BASE2_MAC)) return false;
    instance() = this;
    ready_ = esp_now_register_recv_cb(receive) == ESP_OK;
    uint8_t mac[6] = {};
    esp_wifi_get_mac(WIFI_IF_STA, mac);
    Serial.printf("MAC V2: %02X:%02X:%02X:%02X:%02X:%02X\n", mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
    return ready_;
  }
  bool ready() const { return ready_; }
  void waitForStart(bool enabled, uint32_t now) {
    ++generation_;
    gate_.arm(enabled && ready_, now);
    pendingStart_ = countdownBegan_ = false;
    newReady_ = 0;
    // Reset retransmissions already scheduled continue independently.
  }
  bool takeStart() { bool value = pendingStart_; pendingStart_ = false; return value; }
  uint8_t takeNewReady() { uint8_t value = newReady_; newReady_ = 0; return value; }
  bool takeCountdownBegan() { bool value = countdownBegan_; countdownBegan_ = false; return value; }
  const zona::ReadyGate &gate() const { return gate_; }
  void update(uint32_t now) {
    if (!ready_) return;
    uint32_t lost = dropped_.exchange(0);
    if (lost) Serial.printf("[%lu] BASE_RX_QUEUE_FULL lost=%lu\n", (unsigned long)now, (unsigned long)lost);
    Frame frame;
    for (uint8_t i = 0; i < 8 && xQueueReceive(queue_, &frame, 0) == pdTRUE; ++i) {
      if (frame.generation != generation_.load() || !gate_.waiting()) continue;
      zona::BaseMessage message;
      memcpy(&message, frame.data, sizeof(message));
      message.tipo[15] = '\0';
      if (strcmp(message.tipo, "READY") != 0) continue;
      bool authorized = (message.baseId == 1 && memcmp(frame.sender, hw::BASE1_MAC, 6) == 0) ||
                        (message.baseId == 2 && memcmp(frame.sender, hw::BASE2_MAC, 6) == 0);
      if (!authorized) { Serial.println("BASE READY ignorado: MAC/ID nao corresponde"); continue; }
      bool countedBefore = gate_.counting();
      if (gate_.accept(message.baseId, now)) newReady_ |= 1U << (message.baseId - 1);
      if (!countedBefore && gate_.counting()) countdownBegan_ = true;
      zona::BaseMessage ack = {};
      strcpy(ack.tipo, "ACK_READY");
      ack.baseId = message.baseId;
      ack.seq = message.seq;
      send(frame.sender, ack);
      Serial.printf("[%lu] BASE READY id=%u seq=%lu ack solicitado\n",
        (unsigned long)now, message.baseId, (unsigned long)message.seq);
    }
    if (gate_.pollStart(now)) {
      pendingStart_ = true;
      reset_.start(now);
      Serial.printf("[%lu] BASES prontas: inicio local da partida\n", (unsigned long)now);
    }
    if (reset_.due(now)) {
      zona::BaseMessage message = {};
      strcpy(message.tipo, "RESET");
      message.reset = true;
      message.seq = now;
      send(hw::BASE1_MAC, message);
      send(hw::BASE2_MAC, message);
    }
  }
 private:
  struct Frame {
    uint32_t generation;
    uint8_t sender[6];
    uint8_t data[sizeof(zona::BaseMessage)];
  };
  StaticQueue_t queueState_;
  uint8_t queueBuffer_[16 * sizeof(Frame)] = {};
  QueueHandle_t queue_ = nullptr;
  std::atomic<uint32_t> generation_{0}, dropped_{0};
  zona::ReadyGate gate_;
  zona::ResetBurst reset_;
  bool ready_ = false, pendingStart_ = false, countdownBegan_ = false;
  uint8_t newReady_ = 0;
  static BaseRadio *&instance() { static BaseRadio *value = nullptr; return value; }
  bool addPeer(const uint8_t *mac) {
    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, mac, 6);
    peer.channel = 0;
    peer.encrypt = false;
    return esp_now_add_peer(&peer) == ESP_OK;
  }
  void send(const uint8_t *mac, const zona::BaseMessage &message) {
    esp_err_t result = esp_now_send(mac, reinterpret_cast<const uint8_t *>(&message), sizeof(message));
    if (result != ESP_OK) Serial.printf("[%lu] BASE_TX_ERROR type=%s result=%d\n",
      (unsigned long)millis(), message.tipo, int(result));
  }
  static void receive(const esp_now_recv_info_t *info, const uint8_t *data, int length) {
    BaseRadio *self = instance();
    if (!self || !info || !data || length != sizeof(zona::BaseMessage)) return;
    Frame frame;
    frame.generation = self->generation_.load();
    memcpy(frame.sender, info->src_addr, 6);
    memcpy(frame.data, data, sizeof(frame.data));
    if (xQueueSend(self->queue_, &frame, 0) != pdTRUE) ++self->dropped_;
  }
};
