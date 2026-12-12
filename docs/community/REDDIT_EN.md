# Reddit draft — English

**Not submitted. The repository URL below is planned; wait until the repository and files are published, then verify the target subreddit's rules. MIT License; author: Emerson da Rocha.**

## Title

I'm opening up my ESP32 airsoft game controller: four game modes, OLED and two NeoPixel rings

## Body

I'm developing FieldForge ESP32, an airsoft objective/game controller originally built as the Zona de Combate V2 prototype. V2 combines an ESP32-WROOM, a 0.96-inch SSD1306 OLED, three buttons, two 12-pixel NeoPixel rings and a MOSFET-switched siren in one device.

The firmware supports Domination, Bomb, Conquest and Sabotage, with match durations up to 120 minutes. It can start locally after a configurable delay; starting through two external ESP-NOW bases is optional.

Source: https://github.com/emersonrs01/fieldforge-esp32. MIT License. Author: Emerson da Rocha.

I'm sharing the firmware, host-side tests, component diagnostics and editable enclosure CAD/STLs. Code and documentation were developed with AI assistance and local review/testing.

This is an early prototype, not a field-proven design. The OLED passed a physical test; the complete V2 assembly has not. I'm still investigating coupled readings on two button inputs, measuring requirements for a new 5 V siren and checking enclosure fit. The enclosure pictures are CAD renders, not photos of a finished build.

For people who build game props: would you use separate boost-converter branches for the siren and NeoPixels from the same 1S2P pack? Which electrical measurements and field tests would you prioritize before putting this in a game?

The repository documents these open questions. Contributions with reproducible measurements, electrical review, mechanical dimensions or game testing would be welcome.
