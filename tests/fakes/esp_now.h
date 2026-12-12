#pragma once
#include <Arduino.h>
#include <esp_wifi.h>
struct esp_now_recv_info_t { uint8_t src_addr[6]; };
struct esp_now_peer_info_t { uint8_t peer_addr[6]; uint8_t channel; bool encrypt; };
namespace Fake {
using Callback = void (*)(const esp_now_recv_info_t *, const uint8_t *, int);
inline Callback &callback() { static Callback value = nullptr; return value; }
}
inline int esp_now_init() { return Fake::radioFails ? -1 : ESP_OK; }
inline int esp_now_add_peer(const esp_now_peer_info_t *) { return ESP_OK; }
inline int esp_now_register_recv_cb(Fake::Callback callback) { Fake::callback() = callback; return ESP_OK; }
inline int esp_now_send(const uint8_t *mac, const uint8_t *data, size_t size) {
  Fake::Tx tx; memcpy(tx.mac,mac,6); tx.data.assign(data,data+size);
  Fake::sent.push_back(tx); return ESP_OK;
}
