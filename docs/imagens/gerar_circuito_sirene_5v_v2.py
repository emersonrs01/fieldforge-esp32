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


W,H=2400,1700
parts=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}">','<style>text{font-family:Segoe UI,Arial,sans-serif}.wire{fill:none;stroke-linecap:round;stroke-linejoin:round}</style>']
rect(0,0,W,H,"#edf2f8","#edf2f8",0)
txt(60,73,"V2  |  SIRENE 5 V — ALIMENTAÇÃO COMPARTILHADA",46,INK,True)
txt(60,121,"Guia de ligações para montagem • IRLZ44N • comando pelo GPIO 18 • fonte 5 V compartilhada",27,MUTED)
card(60,160,1500,1030,"1  LIGAÇÕES ELÉTRICAS",BLUE)
# Redes de potencia. Diodo em paralelo com a carga; capacitor entre V+ e GND.
line([(170,350),(1400,350)],RED,6)
line([(170,1060),(1400,1060)],GND,6)
dot(170,350,RED,9);dot(170,1060,GND,9)
txt(170,298,"J1 +  5 V REGULADOS DO MT3608 COMPARTILHADO",28,RED,True)
txt(170,1110,"J1 −  GND COMUM DA FONTE DE 5 V",28,GND,True)
txt(170,1154,"Unir ao GND do ESP32. Retorno da sirene direto à fonte, com fio adequado.",25,MUTED)
# Sirene.
line([(1010,350),(1010,460)],RED,6);dot(1010,350,RED)
rect(930,460,160,160,"#fff1e8","#cb7936",20)
txt(1010,510,"+",34,RED,True,"middle")
txt(1010,557,"SIRENE",26,INK,True,"middle")
txt(1010,609,"−",34,ORANGE,True,"middle")
line([(1010,620),(1010,650),(815,650)],ORANGE,6)
txt(930,428,"J3",25,INK,True)
# MOSFET como bloco funcional: pinagem fisica na coluna direita.
rect(735,675,165,140,"#e9edf4","#7a8aa1",8)
txt(817,714,"Q1",27,INK,True,"middle")
txt(817,754,"IRLZ44N",26,INK,True,"middle")
line([(815,650),(815,675)],ORANGE,6)
line([(815,815),(815,1060)],GND,6);dot(815,1060,GND)
txt(831,666,"D · pino 2",23,ORANGE,True)
txt(831,847,"S · pino 3",23,GND,True)
# Comando e resistor serie.
line([(170,750),(350,750)],DATA,5)
resistor(350,750,"R1 · 330 Ω")
line([(454,750),(735,750)],DATA,5)
dot(170,750,DATA,9)
txt(170,680,"J2: ESP32",28,DATA,True)
txt(170,716,"GPIO 18",28,DATA,True)
txt(635,719,"G · pino 1",23,DATA,True)
# Pull-down depois de R1, fisicamente junto ao gate/source.
dot(540,750,DATA)
line([(540,750),(540,885)],DATA,5)
resistor(540,885,"R2 · 10 kΩ",vertical=True)
line([(540,957),(540,1060)],GND,5);dot(540,1060,GND)
txt(170,978,"Pull-down próximo ao Q1:",25,INK,True)
txt(170,1015,"entre Gate e Source.",25,MUTED)
# Diodo com faixa no lado positivo.
line([(1225,350),(1225,470)],RED,5);dot(1225,350,RED)
rect(1204,470,42,88,"#293344","#293344",5)
rect(1205,478,40,9,"#dce5ef","#dce5ef",0)
line([(1225,558),(1225,650),(1010,650)],ORANGE,5);dot(1010,650,ORANGE)
txt(1270,470,"D1",25,INK,True)
txt(1270,506,"1N5822",25,INK,True)
txt(1270,545,"Faixa = K",24,RED,True)
txt(1130,700,"K → + da sirene",24,RED,True)
txt(1130,738,"A → − da sirene / D",24,ORANGE,True)
# Capacitor eletrolitico.
line([(1400,350),(1400,825)],RED,5);dot(1400,350,RED)
line([(1375,825),(1425,825)],RED,5)
line([(1375,849),(1425,849)],GND,5)
line([(1400,849),(1400,1060)],GND,5)
txt(1350,813,"+",28,RED,True)
txt(1100,913,"C1 · 470 µF / 25 V",25,INK,True)
txt(1100,950,"+ no V+; − no GND",24,MUTED)
txt(1100,990,"Próximo de J1/Q1.",24,MUTED)
# Pinagem fisica.
card(1600,160,740,650,"2  IRLZ44N — VISTO DE FRENTE",BLUE)
rect(1870,285,200,85,"#b9c3cf","#76879c",10)
parts.append('<circle cx="1970" cy="325" r="19" fill="#edf2f8" stroke="#76879c" stroke-width="3"/>')
rect(1845,355,250,200,"#202a38","#121b28",10)
txt(1970,430,"IRLZ44N",34,"#ffffff",True,"middle")
txt(1970,478,"Face escrita",26,"#c7d3e2",False,"middle")
for x,label,col in [(1885,"1 · G",DATA),(1970,"2 · D",ORANGE),(2055,"3 · S",GND)]:
 line([(x,555),(x,635)],"#8c99a8",13)
 txt(x,678,label,27,col,True,"middle")
lines(1640,735,["Pernas para baixo. Aba metálica = Drain (D).","A aba deve ficar isolada de GND e outras partes metálicas."],24,MUTED,34)
# Componentes e organizacao.
card(1600,840,740,790,"3  PEÇAS E MONTAGEM",GREEN)
items=["Q1  IRLZ44N, encapsulamento TO-220","R1  330 Ω / ¼ W em série com o Gate","R2  10 kΩ / ¼ W entre Gate e Source","D1  1N5822 em paralelo com a sirene","C1  470 µF / 25 V entre V+ e GND","J1  Borne 2 vias: V+ e GND da fonte","J2  Conector 2 vias: GPIO 18 e GND","J3  Borne 2 vias: + e − da sirene"]
lines(1640,956,items,25,INK,43)
rect(1630,1314,680,273,"#eff7f2","#b0d2bf",12)
lines(1650,1356,["Na placa perfurada:","• R1 e R2 junto aos terminais do Q1.","• D1 próximo da sirene / conector J3.","• Fios de potência separados do sinal.","• J2 GND ligado à mesma rede do Source.","• C2 opcional: 100 nF / 50 V em paralelo a C1."],24,INK,39)
# Notas essenciais para a topologia existente.
card(60,1220,1500,410,"4  CONFERÊNCIAS ANTES DE ENERGIZAR",ORANGE)
lines(95,1340,["Usar sirene de 5 V e conferir a saída do MT3608 antes de ligar os componentes.","Os mesmos 5 V alimentam VIN do ESP32, anéis e sirene, com ramais separados.","Manter as duas 18650 em paralelo (1S2P); a sirene dispensa a bateria de 7,4 V.","IRLZ44N: condução com Gate em 3,3 V precisa de teste sob carga; não é garantida.","Somar as correntes de pico da sirene, ESP32 e LEDs; verificar capacidade da fonte.","Este desenho é um guia de conexões, não um layout de PCB pronto para fabricar."],26,INK,44)
txt(60,1672,"Referências: datasheets Infineon IRLZ44NPbF e Vishay 1N5822. D1 reduz transientes de cargas indutivas; não corrige falta de corrente da fonte.",23,MUTED)
parts.append('</svg>')
from pathlib import Path
out=Path(__file__).parent/'circuito-sirene-5v-v2.svg'
out.write_text('\n'.join(parts),encoding='utf-8')
print(out)
