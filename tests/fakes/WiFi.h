#pragma once
#define WIFI_STA 1
class FakeWiFi { public: void mode(int) {} void disconnect() {} };
static FakeWiFi WiFi;
