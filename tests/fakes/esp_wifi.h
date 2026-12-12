#pragma once
#include <Arduino.h>
using esp_err_t = int;
#define ESP_OK 0
#define WIFI_IF_STA 0
#define WIFI_PROTOCOL_LR 8
inline int esp_wifi_set_protocol(int,int) { return Fake::radioFails ? -1 : ESP_OK; }
inline int esp_wifi_get_mac(int,uint8_t *out) {
  const uint8_t mac[6] = {0x20,0x9B,0xA9,0x61,0xC7,0xD0};
  memcpy(out,mac,6); return ESP_OK;
}
