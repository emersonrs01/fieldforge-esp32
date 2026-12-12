# Validação do candidato de publicação

Executada localmente nesta cópia em 2026-12-12, após alterar os dados dos anéis para GPIO22/23 e substituir os MACs reais das bases por exemplos fictícios. Nenhum upload ou teste físico novo foi feito nesta preparação.

## Compilação

PlatformIO, placa esp32dev, plataforma espressif32 8.0.0. Dependências resolvidas no ensaio: Adafruit GFX 1.13.0, SSD1306 2.5.18, BusIO 1.17.4 e NeoPixel 1.15.6.

| Projeto | Resultado | RAM | Flash |
|---|---|---:|---:|
| Firmware raiz | SUCCESS | 49.064 bytes | 1.034.969 bytes |
| examples/teste_oled | SUCCESS | 23.684 bytes | 355.452 bytes |
| examples/teste_reed | SUCCESS | 22.132 bytes | 291.036 bytes |
| examples/teste_leds_botoes | SUCCESS | 24.508 bytes | 378.989 bytes |

Os valores de memória da tabela são da compilação local. Após a publicação, os cinco jobs da [CI no GitHub](https://github.com/emersonrs01/fieldforge-esp32/actions/runs/48933337197) também concluíram com sucesso: testes nativos, firmware raiz e os três exemplos. O código validado remotamente corresponde ao commit `1a68475f6eb1c32f96e21080caf483c671d59a5a`. Foram confirmadas as mesmas 380.728 verificações nativas nos logs remotos. Isso não comprova funcionamento físico. Metadados em [validacao_local.json](validacao_local.json); os logs locais de compilação ficam no cache `.pio/publication-checks/`, fora do pacote público.

## Testes nativos

| Suíte | Verificações aprovadas |
|---|---:|
| test_games.cpp | 376.357 |
| test_siren.cpp | 234 |
| test_v2.cpp | 4.097 |
| test_v2_app.cpp | 40 |
| Total | **380.728** |

Execução com `python tests/run_native.py` usando Zig 0.14.1 em modo C++11 e `-Wall -Wextra -Werror -pedantic`. Os testes cobrem regras, temporização, rollover, filtros de botões, sirene, anéis, início local e por bases, e setup/loop real com periféricos simulados. A simulação substitui leituras e saídas elétricas; não reproduz a fiação do usuário.

## CAD

Cinco malhas auditadas: base, tampa, alça, suporte do anel e cupom. Todas com arestas fechadas/manifold, orientação consistente, sem triângulos degenerados, volume positivo e um componente conectado. [Relatório](../3d/validacao_stl.json). Isso não valida encaixes, resistência ou proteção ambiental.

## Histórico físico que pode ser afirmado

- OLED 0,96 polegada funcionando em 3V3, SDA21/SCL19 e endereço 0x3C.
- Exemplo LEDs/botões anteriormente gravado em um ESP32. A execução completa dos anéis não foi confirmada pelo usuário.
- Diagnóstico Serial anterior registrou dez pressões e dez solturas simultâneas em GPIO32/33 ao testar botões separados; GPIO25 respondeu separadamente. A origem da falha física não foi encerrada. Logs brutos pessoais não estão incluídos.
- Firmware completo dos jogos, sirene de 5 V com fonte compartilhada, alcance das bases e gabinete impresso ainda pendentes de validação física integrada.

Não anunciar testes em campo ou resultados elétricos que não foram medidos. Registrar novos ensaios com montagem, alimentação, versão, procedimento e resultado observável.
