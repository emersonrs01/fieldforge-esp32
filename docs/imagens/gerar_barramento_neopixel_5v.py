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


W,H=2500,1700
parts=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}">','<style>text{font-family:Segoe UI,Arial,sans-serif}.wire{fill:none;stroke-linecap:round;stroke-linejoin:round}</style>']
rect(0,0,W,H,"#edf2f8","#edf2f8",0)
txt(60,73,"V2  |  PLACA DOS NEOPIXELS — BARRAMENTOS 5 V E GND",44,INK,True)
txt(60,123,"Dois anéis de 12 LEDs • 2 resistores de 330 Ω • capacitor de 1000 µF • dados diretos do ESP32",28,MUTED)
card(60,170,1600,1300,"1  VISTA SUPERIOR — COMPONENTES E FIOS",BLUE)
rect(100,335,1510,900,"#d7bd87","#b59b69",12)
for x in range(125,1600,35):
 for y in range(360,1220,35):parts.append(f'<circle cx="{x}" cy="{y}" r="3.5" fill="#9d8353"/>')
# Positivo superior e direito. Retorno inferior, esquerdo e direito externo.
line([(250,450),(1480,450),(1480,870),(1370,870)],RED,9)
line([(1480,550),(1370,550)],RED,9)
line([(250,530),(170,530),(170,1100),(1570,1100),(1570,630),(1370,630)],GND,9)
line([(1570,950),(1370,950)],GND,9)
line([(250,870),(170,870)],GND,6)
# Capacitor em paralelo na entrada, com pernas e polaridade identificadas.
line([(460,450),(460,550)],RED,7)
line([(540,550),(540,610),(170,610)],GND,7)
# Dados separados: resistores em serie apenas no DIN.
line([(250,710),(970,710)],BLUE,6)
line([(1080,710),(1370,710)],BLUE,6)
line([(250,790),(900,790),(900,1030),(970,1030)],DATA,6)
line([(1080,1030),(1370,1030)],DATA,6)
# Ponte do GND no cruzamento com +5 V: nao e juncao.
parts.append('<rect x="1465" y="616" width="30" height="28" fill="#d7bd87"/>')
line([(1480,614),(1480,646)],RED,9)
parts.append(f'<path d="M1463,630 Q1480,600 1497,630" fill="none" stroke="#d7bd87" stroke-width="17"/>')
parts.append(f'<path d="M1463,630 Q1480,600 1497,630" fill="none" stroke="{GND}" stroke-width="9"/>')
for x,y,col in [(460,450,RED),(1480,550,RED),(170,610,GND),(170,870,GND),(1570,950,GND)]:dot(x,y,col,9)
# Conectores com terminais e ordem indicadas; conferir hardware real.
def terminal(x,ys,title,labels,side):
 rect(x-42,min(ys)-36,84,max(ys)-min(ys)+72,'#3b856b','#24634e',8)
 txt(x-42,min(ys)-56,title,28,INK,True,'start' if side=='right' else 'end')
 for yy,label in zip(ys,labels):
  parts.append(f'<circle cx="{x}" cy="{yy}" r="17" fill="#d6dfe5" stroke="#667682" stroke-width="3"/>')
  line([(x-8,yy-7),(x+8,yy+7)],'#667682',3)
  txt(x+(58 if side=='right' else -58),yy-15,label,25,INK,True,'start' if side=='right' else 'end')
terminal(250,[450,530],'J1 · STEP-UP',['+5 V','GND'],'right')
terminal(250,[710,790,870],'J2 · ESP32',['GPIO 22','GPIO 23','GND'],'right')
terminal(1370,[550,630,710],'J3 · ANEL AZUL',['+5 V','GND','DIN'],'left')
terminal(1370,[870,950,1030],'J4 · ANEL VERMELHO',['+5 V','GND','DIN'],'left')
# Resistores axiais; corpo e pernas separados do barramento de potencia.
for y,label in [(710,'RA · 330 Ω / ¼ W'),(1030,'RV · 330 Ω / ¼ W')]:
 line([(970,y),(985,y)],'#8d7b5e',5)
 rect(985,y-16,80,32,'#f2dfb0','#936b35',7)
 line([(1065,y),(1080,y)],'#8d7b5e',5)
 txt(1025,y-41,label,25,INK,True,'middle')
# Eletrolitico em vista superior.
parts.append('<circle cx="500" cy="550" r="60" fill="#274c6e" stroke="#163b5b" stroke-width="3"/>')
for x,col,sign in [(460,RED,'+'),(540,'#ffffff','−')]:
 dot(x,550,'#ffffff',6);txt(x,582,sign,29,col,True,'middle')
txt(600,365,'C1 · 1000 µF',28,INK,True,'middle')
txt(600,408,'10 V ou 16 V',25,INK,False,'middle')
txt(500,661,'Faixa negativa → GND',25,GND,True,'middle')
txt(940,413,'BARRAMENTO +5 V',27,RED,True,'middle')
txt(850,1150,'BARRAMENTO GND / RETORNO COMUM',27,GND,True,'middle')
# Pequena chave de cores e legenda da ponte.
lines(140,1300,['Azul: dados GPIO22. Roxo: dados GPIO23. Vermelho: +5 V. Preto: GND.', 'Pontos redondos indicam junção. A ponte no cruzamento preto/vermelho mantém os fios isolados.', 'Soldar no verso. Usar fios isolados e reforçar os barramentos de potência conforme a corrente.'],25,INK,45)
card(1690,170,750,570,'2  LIGAÇÕES EXATAS',GREEN)
lines(1730,285,['J1: saída regulada de 5 V do MT3608.', '+5 V → C1+ e positivos de J3/J4.', 'GND → C1−, J2 GND e negativos J3/J4.', 'GPIO22 → RA 330 Ω → DIN do anel azul.', 'GPIO23 → RV 330 Ω → DIN do vermelho.', 'C1 fica entre +5 V e GND, em paralelo.', 'Os resistores ficam só nos dados.', 'DOUT dos dois anéis fica sem ligação.'],26,INK,49)
card(1690,770,750,400,'3  PEÇAS',BLUE)
lines(1730,884,['1 capacitor eletrolítico 1000 µF, 10 V ou 16 V.', '2 resistores de 330 Ω / ¼ W.', 'J1: conector de alimentação de 2 vias.', 'J2: conector de dados/GND de 3 vias.', 'J3 e J4: conectores de 3 vias para os anéis.', 'Fenolite com ilhas individuais e fios isolados.'],26,INK,45)
card(1690,1200,750,270,'4  POSICIONAMENTO',ORANGE)
lines(1730,1312,['Montar esta placa perto dos anéis.', 'Resistores próximos de cada DIN.', 'Se os fios de saída forem longos, levar', 'RA/RV para junto dos respectivos anéis.'],26,INK,39)
rect(60,1500,2380,135,'#fff4dc','#ebca87',12)
lines(90,1543,['Esquema para teste sem conversor de nível: dados continuam em 3,3 V; funcionamento depende do modelo do NeoPixel.', 'Alimentação em 5 V não garante compatibilidade com dados de 3,3 V. Verificar a capacidade do step-up para todas as cargas.', 'Posições ilustrativas, sem escala de fabricação. Não é máscara de corrosão; conferir a ordem real dos terminais dos anéis.'],26,'#81520d',37)
txt(60,1676,'Esta placa concentra RA/RV e o capacitor de 1000 µF dos anéis; esses componentes não precisam ser repetidos na placa do ESP32.',25,MUTED)
parts.append('</svg>')
from pathlib import Path
out=Path(__file__).parent/'montagem-barramento-neopixel-5v.svg'
out.write_text('\n'.join(parts),encoding='utf-8');print(out)
