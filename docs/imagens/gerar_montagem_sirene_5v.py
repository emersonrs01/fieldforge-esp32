from html import escape
from math import sin, cos, pi

W,H=3000,2300
parts=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}">']
parts.append('<defs><marker id="arrow" markerWidth="10" markerHeight="10" refX="8" refY="5" orient="auto"><path d="M0,0 L10,5 L0,10 Z" fill="#64748b"/></marker></defs>')
parts.append('<style>text{font-family:Segoe UI,Arial,sans-serif} .wire{fill:none;stroke-linecap:round;stroke-linejoin:round}</style>')
INK="#14263d"; MUTED="#52667f"; RED="#dc3545"; GND="#233044"; DATA="#7953c5"; BLUE="#2374dd"; GREEN="#14866e"; ORANGE="#ba630c"

def rect(x,y,w,h,fill="#ffffff",stroke="#cfdae7",r=18,dash=False):
    parts.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="{fill}" stroke="{stroke}" stroke-width="2"'+(' stroke-dasharray="10 7"' if dash else '')+'/>')
def line(points,color=GND,width=4,dash=False,arrow=False):
    xy=" ".join(f"{x},{y}" for x,y in points)
    attrs=(' stroke-dasharray="9 7"' if dash else '')+(' marker-end="url(#arrow)"' if arrow else '')
    parts.append(f'<polyline class="wire" points="{xy}" stroke="{color}" stroke-width="{width}"{attrs}/>')
def txt(x,y,text,size=27,color=INK,bold=False,anchor="start"):
    weight="700" if bold else "400"
    parts.append(f'<text x="{x}" y="{y}" fill="{color}" font-size="{size}" font-weight="{weight}" text-anchor="{anchor}">{escape(str(text))}</text>')
def lines(x,y,values,size=25,color=INK,step=None,bold=False,anchor="start"):
    for i,value in enumerate(values): txt(x,y+i*(step or size*1.4),value,size,color,bold,anchor)
def dot(x,y,color=GND,r=6):
    parts.append(f'<circle cx="{x}" cy="{y}" r="{r}" fill="{color}"/>')
def ground(x,y,label=True):
    line([(x,y),(x,y+14)])
    for offset,half in ((14,24),(24,16),(34,8)):
        line([(x-half,y+offset),(x+half,y+offset)],GND,3)
    if label:txt(x,y+65,"GND",22,GND,True,"middle")
def net(x,y,label,color=RED):
    dot(x,y,color,6)
    txt(x+14,y+8,label,25,color,True)
def card(x,y,w,h,title,accent=BLUE):
    rect(x,y,w,h)
    line([(x+25,y+72),(x+w-25,y+72)],"#e3e9f1",2)
    rect(x+24,y+21,7,31,accent,accent,3)
    txt(x+48,y+48,title,30,INK,True)
def resistor(x,y,value,color=ORANGE,vertical=False):
    if vertical:
        rect(x-17,y,34,72,"#fff2df",color,3)
        txt(x+30,y+45,value,25,color,True)
    else:
        rect(x,y-19,104,38,"#fff2df",color,3)
        txt(x+52,y-35,value,25,color,True,"middle")
def ring(cx,cy,color):
    parts.append(f'<circle cx="{cx}" cy="{cy}" r="115" fill="#162235" stroke="#516174" stroke-width="4"/>')
    parts.append(f'<circle cx="{cx}" cy="{cy}" r="71" fill="#ffffff" stroke="#516174" stroke-width="3"/>')
    for i in range(12):
        angle=-pi/2+i*2*pi/12
        x=cx+93*cos(angle);y=cy+93*sin(angle)
        rect(round(x-11,2),round(y-11,2),22,22,"#f3f6ff",color,3)
        dot(round(x,2),round(y,2),color,6)



W,H=2400,1810
parts=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}">','<style>text{font-family:Segoe UI,Arial,sans-serif}.wire{fill:none;stroke-linecap:round;stroke-linejoin:round}</style>']
rect(0,0,W,H,"#edf2f8","#edf2f8",0)
txt(60,70,"SIRENE 5 V  |  MONTAGEM EM FENOLITE PERFURADO",45,INK,True)
txt(60,118,"Vista superior, pelo lado dos componentes • ligações com fios isolados • alimentação compartilhada",27,MUTED)
card(60,160,1450,1460,"1  POSIÇÕES E LIGAÇÕES NA PLACA",BLUE)
# Grid ilustrativo: nao e gabarito dimensional de furos.
rect(140,278,1270,1205,"#d7bd87","#b59b69",12)
for c in range(27):
 for r in range(26):
  x=180+45*c;y=315+45*r
  parts.append(f'<circle cx="{x}" cy="{y}" r="5" fill="#a18758"/><circle cx="{x}" cy="{y}" r="2" fill="#f4e3c1"/>')
def pt(c,r):return (180+45*c,315+45*r)
def wire(coords,color,width=8):line([pt(c,r) for c,r in coords],color,width)
def node(c,r,color):dot(*pt(c,r),color,9)
# Barramento positivo e ramais para D1, J3 e C1.
wire([(2,2),(20,2),(20,3)],RED)
wire([(20,3),(16,3)],RED)
wire([(6,2),(6,3)],RED)
# Retorno de potencia e sinal: mesma rede, ramais separados.
wire([(2,4),(1,4),(1,22),(13,22),(13,16)],GND)
wire([(2,13),(1,13)],GND)
wire([(8,3),(8,6),(1,6)],GND)
# Drain -> negativo da sirene e anodo do diodo.
wire([(12,16),(12,18),(18,18),(18,5),(20,5)],ORANGE)
wire([(16,10),(18,10)],ORANGE)
# Comando atraves de R1 e Gate.
wire([(2,11),(4,11)],DATA)
wire([(7,11),(9,11),(9,16),(11,16)],DATA)
# R2 esta entre Gate e Source.
wire([(11,16),(11,18)],DATA)
wire([(11,21),(11,22)],GND)
# Diodo: terminais e corpo, faixa para cima (V+).
wire([(16,3),(16,5)],RED)
wire([(16,8),(16,10)],ORANGE)
x,y=pt(16,5);rect(x-22,y,44,135,"#253044","#1a2433",7)
rect(x-21,y+12,42,12,"#d4dce5","#d4dce5",0)
txt(x-42,y+75,"D1",28,INK,True,"end")
txt(x-40,y-25,"FAIXA → +5 V",24,RED,True,"end")
# Bornes J1 / J3 e conector J2, com fios chegando aos contatos.
def terminal(c,r1,r2,title,labels):
 x,y=pt(c,r1);y2=pt(c,r2)[1]
 rect(x-40,y-28,80,y2-y+56,"#3c876e","#23634e",8)
 for yy in (y,y2):
  parts.append(f'<circle cx="{x}" cy="{yy}" r="17" fill="#d6dfe5" stroke="#667682" stroke-width="3"/>')
  line([(x-9,yy-7),(x+9,yy+7)],"#667682",3)
 txt(x-55,y-45,title,28,INK,True)
 for yy,label in zip((y,y2),labels):txt(x+53,yy+(55 if label=="GPIO 18" else 9),label,25,INK,True)
terminal(2,2,4,"J1 · ENTRADA",["+5 V","GND"])
terminal(2,11,13,"J2 · ESP32",["GPIO 18","GND"])
terminal(20,3,5,"J3 · SIRENE",["+ sirene","− sirene"])
# Capacitor: polaridade nos pinos; vista superior simbolica.
x,y=pt(7,3)
parts.append(f'<circle cx="{x}" cy="{y}" r="62" fill="#274c6e" stroke="#163b5b" stroke-width="3"/>')
for c,mark,color in [(6,"+",RED),(8,"−","#dce7f1")]:
 px,py=pt(c,3);dot(px,py,"#ffffff",7);txt(px,py+39,mark,27,color,True,"middle")
txt(x,y-125,"C1 · 470 µF / 25 V",24,INK,True,"middle")
txt(x,y+91,"Faixa − no GND",24,GND,True,"middle")
# R1 axial e seus terminais.
a,b=pt(4,11),pt(7,11);line([a,b],"#8b7d62",6)
rect(a[0]+24,a[1]-15,b[0]-a[0]-48,30,"#f2dfb0","#936b35",7)
txt((a[0]+b[0])/2,a[1]-35,"R1 · 330 Ω",26,INK,True,"middle")
# R2 axial vertical, longe do terminal Drain.
a,b=pt(11,18),pt(11,21);line([a,b],"#8b7d62",6)
rect(a[0]-15,a[1]+24,30,b[1]-a[1]-48,"#f2dfb0","#936b35",7)
txt(a[0]-33,(a[1]+b[1])/2,"R2",26,INK,True,"end")
txt(a[0]-33,(a[1]+b[1])/2+34,"10 kΩ",26,INK,True,"end")
# Q1 de frente: G D S da esquerda para direita. Sem inverter o encapsulamento.
x,y=pt(12,16)
rect(x-82,y-205,164,55,"#b8c2cc","#6d7c8d",6)
parts.append(f'<circle cx="{x}" cy="{y-179}" r="12" fill="#d7bd87" stroke="#7c8996" stroke-width="2"/>')
rect(x-92,y-155,184,103,"#202b3b","#182233",8)
txt(x,y-114,"IRLZ44N",27,"#ffffff",True,"middle")
txt(x,y-77,"face escrita",20,"#cad5e2",False,"middle")
for c,label,color in [(11,"1 G",DATA),(12,"2 D",ORANGE),(13,"3 S",GND)]:
 px,py=pt(c,16);line([(px,py-52),(px,py)],"#8a98a7",9)
 txt(px,py+38,label,22,color,True,"middle")
# Ponte visual no cruzamento Drain/Source: sem contato eletrico.
cx,cy=pt(13,18)
parts.append(f'<rect x="{cx-11}" y="{cy-14}" width="22" height="28" fill="#d7bd87"/>')
line([(cx-12,cy),(cx+12,cy)],ORANGE,8)
parts.append(f'<path d="M{cx},{cy-14} Q{cx+25},{cy} {cx},{cy+14}" fill="none" stroke="#d7bd87" stroke-width="14"/>')
parts.append(f'<path d="M{cx},{cy-14} Q{cx+25},{cy} {cx},{cy+14}" fill="none" stroke="{GND}" stroke-width="8"/>')
# Somente pontos marcados sao juncoes, demais cruzamentos sao fios isolados.
for c,r,color in [(6,2,RED),(20,3,RED),(16,3,RED),(1,6,GND),(1,13,GND),(11,22,GND),(13,22,GND),(18,10,ORANGE),(11,16,DATA)]:node(c,r,color)
txt(172,1530,"Fios se cruzando sem ponto: manter isolados; não soldar entre si.",26,INK,True)
txt(172,1570,"Ilhas individuais. Soldar no verso; conferir continuidade pela lista ao lado.",25,MUTED)
# Notas e netlist independente da imagem.
card(1550,160,790,590,"2  CONFERÊNCIA DAS LIGAÇÕES",GREEN)
lines(1590,280,["+5 V: J1+, J3+, faixa de D1 e C1+.","GND: J1−, Source (3), base de R2, C1−", "             e GND do ESP32 (J2).", "GPIO 18 → R1 de 330 Ω → Gate (1).", "R2 de 10 kΩ: Gate (1) ↔ Source (3).", "Drain (2) → J3− → lado sem faixa de D1.","Aba metálica do Q1 também é Drain.","Nunca unir J3− diretamente ao GND."],25,INK,49)
card(1550,780,790,380,"3  ALIMENTAÇÃO ÚNICA DE 5 V",BLUE)
lines(1590,897,["2 × 18650 em paralelo (1S2P)","                  ↓", "MT3608 regulado em 5,0 V", "                  ↓", "Ramais separados: ESP32 VIN, LEDs e J1.","Todos os GNDs em comum; sirene retorna à fonte."],26,INK,41)
card(1550,1190,790,430,"4  PEÇAS E LIMITES",ORANGE)
lines(1590,1305,["D1: 1N5822; R1/R2: resistores de ¼ W.","C1: 470 µF / 25 V, respeitando polaridade.","C2 opcional: 100 nF em paralelo com C1.","Somar consumo da sirene, ESP32 e 24 LEDs.","Confirmar capacidade real do conversor/fiação.","Q1 em 3,3 V: medir condução e aquecimento.","Sugestão de placa: 80 × 70 mm ou maior."],25,INK,42)
rect(60,1650,2280,110,"#fff4dc","#ebca87",12)
txt(90,1694,"POSICIONAMENTO ILUSTRATIVO: ajustar furos ao passo dos componentes reais; esta imagem não está em escala de fabricação.",27,"#81520d",True)
txt(90,1734,"Para fenolite virgem ou placa com trilhas contínuas, é necessário outro desenho. Esta montagem usa ilhas independentes e fios isolados.",25,"#81520d")
parts.append('</svg>')
from pathlib import Path
out=Path(__file__).parent/'montagem-sirene-5v-fenolite.svg'
out.write_text('\n'.join(parts),encoding='utf-8')
print(out)
