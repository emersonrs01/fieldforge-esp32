# FieldForge ESP32 — community airsoft game controller

[Português](README.md)

Originally developed as the Zona de Combate V2 prototype, now prepared for community collaboration.

**Development prototype under the [MIT License](LICENSE). Copyright (c) 2026 Emerson da Rocha. Public repository: https://github.com/emersonrs01/fieldforge-esp32. The Reddit announcement has not been posted. Third-party dependencies retain their own licenses.**

A single ESP32-WROOM combines an SSD1306 128×64 OLED, three buttons, two 12-pixel NeoPixel rings and a locally switched siren. Game modes are Domination, Bomb, Conquest and Sabotage. Match duration is 5–120 minutes; local start delay is 0–300 seconds. Starting through two ESP-NOW bases is optional. Remote base firmware is not included.

## Hardware status

The OLED was physically tested at 0x3C. A button diagnostic observed GPIO32 and GPIO33 changing together while one button was pressed; the wiring/board cause remains unresolved. LED diagnostics were flashed, but complete physical operation is not confirmed. The full V2 assembly, new 5 V siren, converter capacity and radio range are not field-validated. STL meshes were checked; component fits remain provisional.

Pins in this copy: OLED SDA21/SCL19, blue button32, red button33, back25, siren MOSFET18, blue DIN22 and red DIN23. Buttons connect to GND with internal pull-ups. OLED VCC is 3.3 V; rings use regulated 5 V with common ground. Never connect 5 V to an ESP32 GPIO. Direct 3.3 V data into 5 V NeoPixels is a test arrangement, not guaranteed compatibility.

## Build

```sh
pio run -e esp32dev
python tests/run_native.py
```

The native tests need Python 3 and a C++ compiler or Zig. Component examples are independent PlatformIO projects under `examples/`. No build command automatically uploads firmware.

See [hardware](docs/HARDWARE.md), [game rules](docs/MODOS.md), [validation](docs/VALIDACAO.md) and [3D CAD](3d/README.md). Default remote MACs are dummy values; configure actual devices before using radio start. The current power proposal is a shared regulated 5 V source with separate branches; the siren load and converter still require measurement.

This project was developed with AI assistance and local review/tests. Drawings and CAD renders are illustrations, not evidence of a fully working assembly. Contributions addressing reproducible electrical tests, measured dimensions and game testing are welcome; see [CONTRIBUTING.md](CONTRIBUTING.md).
