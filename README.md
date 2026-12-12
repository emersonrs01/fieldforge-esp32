# FieldForge ESP32 — controlador comunitário de jogos de airsoft

Originado do protótipo Zona de Combate V2, para experimentar e melhorar jogos em comunidade.

[English](README.en.md) · [Hardware](docs/HARDWARE.md) · [Modos](docs/MODOS.md) · [Validação](docs/VALIDACAO.md) · [Gabinete 3D](3d/README.md)

**Protótipo em desenvolvimento, licenciado sob MIT. Autor: Emerson da Rocha. Repositório público: https://github.com/emersonrs01/fieldforge-esp32. O tópico do Reddit ainda não foi publicado.**

Um único ESP32-WROOM reúne cronômetro, OLED de 0,96 polegada, três botões, dois anéis NeoPixel de 12 LEDs e acionamento local de sirene para partidas de airsoft. O início pode ser local, com espera configurável, ou por duas bases externas opcionais via ESP-NOW.

O projeto contém firmware, exemplos de teste, diagramas de ligação e um gabinete paramétrico. A proposta atual usa uma alimentação de 5 V compartilhada, com ramais separados para lógica, LEDs e sirene. O consumo da nova sirene ainda precisa ser confirmado.

## Estado real

| Parte | Evidência disponível |
|---|---|
| OLED SSD1306 128×64 | Testado fisicamente em 3V3, SDA21/SCL19, endereço 0x3C |
| Botões | Teste físico registrou GPIO32 e GPIO33 juntos ao apertar um botão; causa elétrica ainda em investigação |
| Anéis | Exemplo compilado e gravado para GPIO22/23; funcionamento físico completo ainda não confirmado |
| Firmware de jogos V2 | Compilação e simulação em computador; não validado como conjunto completo em campo |
| Sirene de 5 V / fonte compartilhada | Proposta; modelo, corrente, pico e adequação do conversor pendentes |
| ESP-NOW | Lógica testada em simulação; bases externas e enlace físico pendentes |
| Gabinete | Malhas STL auditadas; medidas e encaixes reais ainda não confirmados |

Os renders e diagramas são ilustrações de projeto, não fotos de uma montagem validada. A versão é destinada a experimentação e colaboração, não a anúncio de produto pronto.

## Funções

- Dominação, Bomba, Conquista e Sabotagem: [regras e ajustes](docs/MODOS.md).
- Partidas de 5 a 120 minutos, em passos de 5 minutos.
- Início temporizado de 0 a 300 segundos; ESP-NOW opcional.
- Progresso e equipe indicados nos anéis; testes administrativos de LEDs e sirene.
- Logs Serial de eventos e temporização da sirene, sem medição de corrente ou confirmação sonora.

## Pinagem desta cópia

| Função | GPIO |
|---|---:|
| OLED SDA / SCL | 21 / 19 |
| Azul / NEXT | 32 |
| Vermelho / SELECT | 33 |
| VOLTAR | 25 |
| Gate do MOSFET da sirene | 18 |
| DIN anel azul / vermelho | **22 / 23** |

Botões normalmente abertos para GND, com pull-up interno. OLED alimentado em 3V3. Anéis e sirene recebem 5 V da fonte, por ramais apropriados; nunca diretamente de um GPIO. A ordem física dos pinos varia entre DevKits: conferir a serigrafia. Desconectar o reed de GPIO23 ao usar esse pino para o anel.

A configuração está em [hardware_config.h](include/hardware_config.h). GPIO22/23 substituem os 16/17 usados no rascunho anterior. Os MACs das bases nesta cópia são **endereços fictícios de exemplo**: configurar os seus antes de selecionar início por BASES. Não há firmware das bases remotas neste repositório.

## Compilar e testar

Requer PlatformIO Core, ou extensão PlatformIO no VS Code. Para os testes nativos, Python 3 e g++/clang++ ou Zig conforme o runner.

```sh
pio run -e esp32dev
python tests/run_native.py
```

O comando de compilação não grava o ESP32. Depois de conferir a placa e o circuito, o upload explícito é:

```sh
pio run -e esp32dev -t upload --upload-port PORTA_DO_ESP32
pio device monitor -b 115200 -p PORTA_DO_ESP32
```

No Windows a porta pode ser COM5; no Linux, /dev/ttyUSB0 ou /dev/ttyACM0. Usar a porta detectada no seu computador, não copiar esses exemplos cegamente.

## Testar os componentes separadamente

| Pasta | Teste |
|---|---|
| [examples/teste_oled](examples/teste_oled/README.md) | Busca I2C, texto e contador |
| [examples/teste_leds_botoes](examples/teste_leds_botoes/README.md) | Varredura de 12 pixels por anel e botões independentes |
| [examples/teste_reed](examples/teste_reed/README.md) | Contato magnético GPIO23/GND; alternativa ao uso desse GPIO nos LEDs |

Exemplo de compilação: `pio run -d examples/teste_leds_botoes`. Cada exemplo é um firmware separado; gravá-lo substitui o programa anterior. O firmware de jogos permanece na raiz.

## Hardware e gabinete

- [Alimentação, componentes e limites](docs/HARDWARE.md).
- [Placa dos anéis, GPIO22/23](docs/imagens/montagem-barramento-neopixel-5v.png).
- [Placa da sirene de 5 V](docs/imagens/montagem-sirene-5v-fenolite.png).
- [Esquema da sirene](docs/imagens/circuito-sirene-5v-v2.png).
- [CAD editável, STLs e limites dimensionais](3d/README.md).

![Render CAD do gabinete; protótipo de encaixes ainda não validado](3d/assembly.png)

As montagens desenhadas são para fenolite perfurado de ilhas individuais, com fios isolados. Não são máscaras de corrosão ou layouts de PCB prontos para fabricar. Os dados diretos em 3,3 V com NeoPixels alimentados em 5 V precisam ser validados para o modelo real; um buffer apropriado pode ser necessário.

## Colaborar

Comece por [CONTRIBUTING.md](CONTRIBUTING.md) e pelas pendências em [ROADMAP.md](ROADMAP.md). Ao reportar falhas, informe placa, fonte, pinagem, passos e logs. Diferencie simulação de medição em hardware.

Código, documentação e CAD foram desenvolvidos com assistência de IA e revisão/testes locais. Os diagramas são gerados por scripts; o gabinete mostrado é um render do CAD. Contribuições humanas e verificações físicas são necessárias antes de tratar a montagem como validada.

## Licença e publicação

Código, documentação e CAD próprios sob a [licença MIT](LICENSE). Copyright (c) 2026 Emerson da Rocha. As bibliotecas de terceiros mantêm suas licenças: ver [dependências](THIRD_PARTY_NOTICES.md). A licença foi autorizada pelo autor; a publicação remota permanece pendente conforme o [plano de publicação](PUBLICACAO.md).
