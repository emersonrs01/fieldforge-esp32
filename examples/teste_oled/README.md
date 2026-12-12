# teste_oled

OLED SSD1306 128x64: VCC 3V3, SDA21/SCL19, GND; busca 0x3C/0x3D e exibe contador.

Compilar a partir da raiz:

```sh
pio run -d examples/teste_oled
```

Para gravar, adicionar `-t upload --upload-port PORTA`. A gravação substitui o firmware anterior. Monitor Serial em 115200 baud.
