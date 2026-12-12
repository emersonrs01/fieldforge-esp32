#pragma once
#include <stdint.h>

namespace hw {
constexpr uint8_t OLED_SDA = 21;
constexpr uint8_t OLED_SCL = 19;
constexpr uint8_t BUTTON_NEXT = 32;
constexpr uint8_t BUTTON_SELECT = 33;
constexpr uint8_t BUTTON_BACK = 25;
constexpr uint8_t SIREN_GATE = 18;
constexpr uint8_t BLUE_RING_DATA = 22;
constexpr uint8_t RED_RING_DATA = 23;
constexpr uint8_t PIXELS_PER_RING = 12;
constexpr uint8_t PIXEL_BRIGHTNESS = 32; // 0..255; low initial brightness, not a hardware current limiter.
// EXEMPLOS: substituir pelos MACs reais das bases antes de usar inicio BASES.
constexpr uint8_t BASE1_MAC[6] = {0x02, 0x00, 0x00, 0x00, 0x00, 0x01};
constexpr uint8_t BASE2_MAC[6] = {0x02, 0x00, 0x00, 0x00, 0x00, 0x02};
static_assert(PIXELS_PER_RING == 12, "V2 usa dois aneis de 12 pixels");
static_assert(BLUE_RING_DATA != RED_RING_DATA && BLUE_RING_DATA != SIREN_GATE &&
              RED_RING_DATA != SIREN_GATE, "GPIOs de saida devem ser distintos");
}
