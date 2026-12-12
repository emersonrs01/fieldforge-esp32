# Hardware da proposta atual

A proposta atual usa um único pack 1S2P (duas 18650 em paralelo) e alimentação regulada de 5 V para ESP32, anéis e sirene, com ramais de potência separados e GND comum. Ela substitui a ideia anterior de uma bateria de 7,4 V exclusiva para a sirene. A sirene de 5 V ainda não teve modelo e consumo informados; a capacidade real do conversor continua pendente.

## Componentes

| Item | Quantidade / observação |
|---|---|
| ESP32-WROOM DevKit | 1; confirmar variante, número de pinos e serigrafia |
| OLED SSD1306 I2C 128×64, 0,96 polegada | 1; teste físico em 3V3 e endereço 0x3C |
| Botões normalmente abertos | 3; GPIO32/33/25 para GND |
| Anéis NeoPixel RGB | 2 × 12 LEDs; proposta GRB/800kHz, confirmar modelo |
| Sirene de 5 V | 1; potência, corrente e pico ainda não informados |
| IRLZ44N | 1; acionamento em 3,3 V requer verificação sob carga |
| Resistores 330 Ω / ¼ W | 3: Gate do MOSFET e DIN de cada anel |
| Resistor 10 kΩ / ¼ W | 1, Gate–Source; não usar 1 MΩ como substituição desta proposta |
| Capacitor 1000 µF, 10 V ou 16 V | 1 no barramento dos anéis; observar polaridade |
| Capacitor 470 µF / 25 V | 1 na placa da sirene, conforme desenho |
| Diodo 1N5822 | 1 em paralelo com a sirene: faixa/cátodo no positivo |
| MT3608 | Saída regulada a 5 V; adequação sob carga não confirmada |
| TP4056 e proteção 1S compatível | Recarga do pack em paralelo; não é carregador 2S |

A lista descreve uma proposta de montagem, não um kit com compatibilidade garantida. Porta-baterias, fios, conectores, chave e proteção devem ser dimensionados ao circuito real. Não há preço ou corrente garantida do conjunto.

## Conexões

Pinagem principal em [hardware_config.h](../include/hardware_config.h). OLED VCC em 3V3; SDA21 e SCL19. Botões fecham individualmente GPIO32, GPIO33 ou GPIO25 ao GND. Os sinais 32 e 33 não devem estar unidos. Houve leitura física simultânea desses dois pinos e a causa não foi encerrada.

Nos anéis: GPIO22 → 330 Ω → DIN azul; GPIO23 → 330 Ω → DIN vermelho. VCC de ambos em 5 V, negativos em GND comum, DOUT livre. Colocar resistores perto dos DIN e capacitor em paralelo na alimentação. Não duplicar os resistores se já estiverem na placa separada dos anéis. O reed GPIO23 não pode permanecer conectado enquanto esse pino é saída dos LEDs.

Na sirene: +5 V → positivo da sirene; negativo → Drain; Source → GND. GPIO18 → 330 Ω → Gate, com 10 kΩ entre Gate e Source. IRLZ44N de frente, pernas para baixo: Gate, Drain, Source; a aba metálica é Drain. Diodo 1N5822: faixa no positivo, outra ponta no Drain/negativo da carga. Ele ajuda com transientes indutivos e não substitui avaliação de uma sirene eletrônica específica.

O retorno da sirene deve ir à fonte, sem atravessar fios finos de GND do ESP32. Não alimentar anéis pelo regulador 3V3 do DevKit. Conferir a seleção de alimentação USB/VIN da placa; não ligar ambas simultaneamente sem isolamento/seleção apropriados.

## Limites conhecidos

- ESP32 fornece dados de 3,3 V. Nem todo NeoPixel alimentado em 5 V reconhece esse nível com margem. O desenho atual sem buffer é experimental; para interface garantida conforme o modelo, avaliar 74AHCT125/74HCT125 ou equivalente adequado.
- IRLZ44N não tem resistência de condução garantida em Gate de 3,3 V no datasheet usado. Medir VGS, VDS e aquecimento. Não confundir tensão de limiar com acionamento completo.
- Limitar o brilho no firmware não certifica a capacidade da fonte. Somar ESP32, OLED, LEDs e pico de partida da sirene; medir tensão nos pontos de carga, não apenas na saída do conversor.
- O firmware não mede corrente, carga da bateria nem implementa BMS. O TP4056 não é, por si só, um gerenciador de compartilhamento de carga.
- Desenhos de fenolite usam ilhas individuais e jumpers isolados, não trilhas contínuas nem máscara de corrosão. Respeitar os pontos de junção e os cruzamentos isolados.

## Referências primárias

- [ESP32 DevKitC e alimentação](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/user_guide.html)
- [Boas práticas NeoPixel](https://learn.adafruit.com/adafruit-neopixel-uberguide/best-practices)
- [IRLZ44N](https://www.infineon.com/assets/row/public/documents/24/49/infineon-irlz44n-datasheet-en.pdf)
- [1N5822](https://www.vishay.com/docs/88526/1n5820.pdf)
