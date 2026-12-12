# Rascunho para Reddit — português

**Não enviado. Repositório planejado abaixo; aguardar sua criação e envio dos arquivos antes de postar. Confirmar subreddit/regras. Licença MIT; autor: Emerson da Rocha.**

## Título

Estou abrindo meu controlador de jogos de airsoft com ESP32: quatro modos, OLED e anéis NeoPixel

## Texto

Estou desenvolvendo o FieldForge ESP32, originado do protótipo Zona de Combate V2, um controlador de objetivos para partidas de airsoft. A V2 reúne tudo em um ESP32-WROOM: tela OLED de 0,96 polegada, três botões, dois anéis de 12 LEDs e uma sirene acionada por MOSFET.

O firmware tem Dominação, Bomba, Conquista e Sabotagem. Dá para configurar partidas de até 120 minutos e iniciar com uma espera local. ESP-NOW é opcional para início por duas bases externas.

Repositório: https://github.com/emersonrs01/fieldforge-esp32. Licença MIT. Autor: Emerson da Rocha.

Estou compartilhando os fontes, testes em computador, exemplos para testar componentes e o CAD/STL do gabinete. O código e a documentação foram desenvolvidos com assistência de IA, revisão e testes locais.

O projeto ainda é um protótipo: o OLED foi testado fisicamente, mas a V2 completa não foi validada em campo. Estou investigando dois botões que aparecem pressionados juntos; a alimentação da nova sirene de 5 V e os encaixes do gabinete também precisam de medições. Os renders são do CAD, não fotos de uma montagem pronta.

Quero trocar experiências com quem constrói props ou eletrônica para airsoft. Vocês separariam o ramal da sirene e o dos NeoPixels usando conversores distintos no mesmo pack 1S2P? Que medições e testes de campo priorizariam antes de usar com jogadores?

Se alguém quiser contribuir com revisão elétrica, testes reproduzíveis ou ajustes de encaixe, as pendências estão documentadas no repositório.
