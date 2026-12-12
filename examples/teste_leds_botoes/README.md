# teste_leds_botoes

Anéis de 12 pixels: DIN azul22 e vermelho23, cada um via 330ohms; 5V e GND comum. Botões 32/33/25 para GND. OLED opcional SDA21/SCL19. Remover o reed do GPIO23.

Compilar a partir da raiz:

```sh
pio run -d examples/teste_leds_botoes
```

Para gravar, adicionar `-t upload --upload-port PORTA`. A gravação substitui o firmware anterior. Monitor Serial em 115200 baud.

Ao ligar, varredura de 12 LEDs por anel, depois apaga. Azul/vermelho alternam seus respectivos anéis; VOLTAR apaga ambos. Segurar não repete. Serial: t=varredura, 1=azul, 2=vermelho, 0=apagar, s=estado. Os contadores guardam apertos anteriores; o estado APERTO/SOLTO indica o contato atual.

O diagnóstico físico anterior registrou GPIO32 e GPIO33 pressionados/soltos juntos. Essa pendência não foi resolvida por software nem mascarada ignorando um dos botões.
