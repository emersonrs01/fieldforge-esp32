# Modos e operação

## Uso

Os modos Dominação, Bomba, Conquista e Sabotagem mantem as regras da V1.
NEXT navega/incrementa; SELECT confirma; BACK cancela a configuracao.
Na partida, NEXT e o botao dos atacantes/azul e SELECT o dos defensores/vermelho.
Soltar antes de concluir uma acao zera o progresso. Soltar todos os botoes apos
uma transicao e obrigatorio antes de iniciar outra acao.

BACK sozinho durante 5s encerra a partida. Em Dominação, o placar atual define
o resultado; nos outros modos, o encerramento administrativo cancela a rodada.
Na tela final, soltar os botoes e apertar BACK retorna ao menu.

| Modo | Padrao | Regra |
| --- | --- | --- |
| Dominação | 10min, captura fixa de 3s | Maior tempo de posse vence; neutro nao pontua |
| Bomba | 10min, armar 5s, desarmar 5s, contagem 45s | Armar e depois detonar da vitoria ao ataque; desarme da vitoria a defesa |
| Conquista | 10min, captura 3s | Captura unica encerra com vitoria do ataque; prazo sem captura favorece defesa |
| Sabotagem | 10min, ativar/interromper 5s, contagem 60s | Interromper zera a contagem; nova ativacao inicia do zero |

Bomba armada ou Sabotagem ativa continuam apos o tempo geral. Se a sabotagem
for interrompida na prorrogacao, defensores vencem. Prazos vencidos prevalecem
sobre uma acao que completaria no mesmo instante.

Duracao configuravel de 5 a 120min em passos de 5. Acoes dos novos modos:
1 a 30s em passos de 1. Contagens de Bomba/Sabotagem: 5 a 600s em passos de 5.
As configuracoes ficam em RAM e voltam ao padrao ao selecionar nova rodada.

## Inicio da partida

- TEMPORIZ.: padrao V2; espera de 0 a 300s em passos de 15, padrao 30s.
  Zero inicia imediatamente. Sirene local com sinal de 700ms.
- BASES: aguarda READY das bases1/2; ao confirmar ambas, conta 10s, inicia a
  partida localmente, toca 5s e envia oito pares de RESET sem bloquear o loop.

READYs so sao aceitos enquanto uma partida configurada aguarda as bases.
Tamanho, MAC e baseId sao conferidos. Repeticoes recebem ACK sem repetir
a confirmacao visual/sonora. Pacotes de uma espera anterior sao descartados
por geracao local; o protocolo antigo nao identifica sessoes no enlace.
A V2 nao recebe nem transmite comandos SIRENE para outra central.

## Aneis

- Menu/neutro: apagados.
- Posse/objetivo ativo: anel correspondente aceso na cor da equipe.
- Acao em andamento: progresso de 0 a 12 pixels no anel da equipe que age;
  o anel do dono anterior permanece aceso durante a captura.
- Aguardando bases: cada anel indica sua prontidao; os dois piscam a cada 500ms
  durante a contagem de inicio.
- Resultado: anel do vencedor; ambos apagados em empate/cancelamento.
- Atualizacao somente quando muda o quadro, limitada a cerca de 30Hz.

## Diagnosticos

Menu TESTAR SIRENE: ciclo local de 5s HIGH / 5s LOW, BACK encerra.
Menu TESTAR ANEIS: azul, vermelho, ambos, apagados; fases de 2s, BACK encerra.

Serial 115200: T inicia teste da sirene com sistema ocioso; L testa aneis;
X interrompe os testes/sinal sonoro; ? mostra estado.
T tambem funciona quando o OLED falha: jogos ficam bloqueados, e X volta ao
estado de erro. Na partida, X para o som atual sem mudar o resultado do jogo;
novos eventos posteriores podem solicitar novos sinais.

Logs registram origem, modo, estado, duracao solicitada, HIGH/LOW e duracao
comandada. Eles nao medem VGS, corrente ou confirmam som. Nenhuma sirene e
acionada automaticamente no boot.
