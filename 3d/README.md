# Gabinete V2 — protótipo paramétrico

![Render CAD](assembly.png)

Fonte editável: [gabinete_v2.scad](gabinete_v2.scad). Unidades: mm. A caixa tem 200 × 160 × 85 mm; com a tampa, 88 mm de profundidade. O desenho é um protótipo, sem confirmação de encaixe ou resistência em uso.

| Arquivo | Quantidade |
|---|---:|
| base.stl | 1 |
| tampa.stl | 1 |
| alca.stl | 1; fixa, não articulada |
| suporte_anel.stl | 2 |
| cupom.stl | 1 primeiro, para testar aberturas |

Medidas provisórias: recorte de botão 28,2 mm, janela de anel 37,5 mm, OLED 24 × 14 mm e passo dos furos OLED 23,5 × 23,5 mm. A diagonal de 0,96 polegada não define a PCB. Medir os componentes reais e ajustar os parâmetros antes de imprimir tudo. O cupom verifica aberturas, não todos os postes e furos do OLED.

A tampa usa quatro passagens 3,4 mm, com piloto 2,5 mm na base para parafusos nominais 3 mm autoatarraxantes em plástico. Alça: dois M4 passantes com arruelas/porcas, furos 4,5 mm, passo 84 mm. Suportes dos anéis: quatro M3 cada, passo 48 × 48 mm; espaçadores ajustados à espessura real do conjunto. Confirmar comprimentos e evitar contato com placas/baterias.

No fundo, pontes para abraçadeiras permitem fixar componentes sobre espaçadores isolantes; não há berço exato para baterias ou placas. A grelha lateral não define o encaixe da sirene. Não há vedação ou qualificação contra impactos. Conferir área útil da impressora, material, fatiamento e resistência antes de transportar pela alça.

Editar `part` no SCAD para base/tampa/alca/suporte_anel/cupom ou visualizar assembly/exploded. Para exportar, instalar OpenSCAD e executar `python exportar.py` em ambiente com a ferramenta disponível. As ferramentas portáteis não estão incluídas.

`python validar_stl.py` audita arestas, orientação, volume, degenerações e componente conectado das cinco malhas. O arquivo validacao_stl.json registra a auditoria geométrica original. Isso não verifica encaixes físicos nem prova resistência mecânica. STLs legados da V1 e seus comparativos não fazem parte desta cópia.
