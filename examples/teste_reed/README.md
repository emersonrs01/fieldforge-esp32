# teste_reed

Reed de dois terminais entre GPIO23 e GND, INPUT_PULLUP. Não usar simultaneamente com o DIN vermelho em GPIO23.

Compilar a partir da raiz:

```sh
pio run -d examples/teste_reed
```

Para gravar, adicionar `-t upload --upload-port PORTA`. A gravação substitui o firmware anterior. Monitor Serial em 115200 baud.
