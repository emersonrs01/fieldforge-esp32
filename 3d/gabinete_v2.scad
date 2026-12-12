// Zona de Combate V2 - prototipo mecanico. Unidades: mm.
// Ajuste medidas no inicio antes de exportar. Frente da tampa em Z=0.
part = "assembly"; // base, tampa, alca, suporte_anel, cupom, assembly, exploded
$fn=64;
W=200; H=160; D=85; wall=3; floor_t=3; lid_t=3;
radius=7; fit=0.35;
button_d=28.2; // PROVISORIO: referencia abertura ~28 mm da central V1
ring_d=37.5; // PROVISORIO: confirmar diametro real do anel
ring_y=82; ring_x=[50,150];
oled_window=[24,14]; oled_xy=[100,125];
oled_pitch=[23.5,23.5]; // PROVISORIO: confirmar furos PCB
boss_hole=2.5; // piloto para parafuso autoatarraxante nominal 3 mm
lid_clearance=3.4;
eps=0.02;
module rounded(w,h,r,t){linear_extrude(t) hull() for(x=[r,w-r],y=[r,h-r]) translate([x,y]) circle(r=r);}
module xy_at(v){translate([v[0],v[1],0]) children();}
module zhole(x,y,d,z,h){translate([x,y,z]) cylinder(d=d,h=h);}
module screw_positions(){for(x=[10,W-10],y=[10,H-10]) translate([x,y,0]) children();}
module ring_screws(){for(cx=ring_x,x=[-24,24],y=[-24,24]) translate([cx+x,ring_y+y,0]) children();}
module base(){difference(){union(){
 difference(){rounded(W,H,radius,D); translate([wall,wall,floor_t]) rounded(W-2*wall,H-2*wall,radius-wall,D);}
 // Colunas integradas as paredes por nervuras, furos cegos.
 screw_positions() cylinder(d=13,h=D);
 for(x=[10,W-10],y=[10,H-10]) translate([x<W/2 ? wall : x,y-2,floor_t]) cube([10-wall,4,6]);
 // Reforcos internos da fixacao da alca.
 for(x=[58,142]) translate([x-8,H-10,56]) cube([16,10,18]);
 // Pontes para abracadeiras: canais laterais, sem furar o fundo.
 for(x=[32,78,122,168],y=[35,70,112]) translate([x-7,y-5,floor_t-eps]) difference(){cube([14,10,5+eps]); translate([-eps,2.5,1.5]) cube([14+2*eps,5,2]);}
 }
 screw_positions() translate([0,0,D-19]) cylinder(d=boss_hole,h=20);
 // Janela acustica lateral. A sirene precisa de suporte conforme seu modelo.
 for(z=[34:7:62]) translate([W-wall-1,55,z]) cube([wall+2,45,3]);
 // Furos M4 da alca no painel superior (Y=H).
 for(x=[58,142]) translate([x,H+eps,65]) rotate([90,0,0]) cylinder(d=4.5,h=12);
 }}
module tampa(){difference(){union(){
 rounded(W,H,radius,lid_t);
 // Labio de centragem: 0,35 mm de folga por lado.
 translate([wall+fit,wall+fit,lid_t-eps]) difference(){rounded(W-2*(wall+fit),H-2*(wall+fit),radius-wall,2+eps); translate([1.5,1.5,-eps]) rounded(W-2*(wall+fit)-3,H-2*(wall+fit)-3,radius-wall-1.5,2+3*eps);}
 for(dx=[-oled_pitch[0]/2,oled_pitch[0]/2],dy=[-oled_pitch[1]/2,oled_pitch[1]/2]) translate([oled_xy[0]+dx,oled_xy[1]+dy,lid_t-eps]) cylinder(d=5,h=5+eps);
 }
 // Alivios no labio para encaixar colunas e reforcos da base.
 screw_positions() translate([0,0,lid_t]) cylinder(d=13+2*fit,h=4);
 for(x=[58,142]) translate([x-8-fit,H-10-fit,lid_t]) cube([16+2*fit,11,4]);
 screw_positions() translate([0,0,-eps]) cylinder(d=lid_clearance,h=lid_t+2*eps);
 for(x=[50,100,150]) zhole(x,35,button_d,-eps,lid_t+2*eps);
 for(x=ring_x) zhole(x,ring_y,ring_d,-eps,lid_t+2*eps);
 ring_screws() translate([0,0,-eps]) cylinder(d=3.4,h=lid_t+2*eps);
 translate([oled_xy[0]-oled_window[0]/2,oled_xy[1]-oled_window[1]/2,-eps]) cube([oled_window[0],oled_window[1],lid_t+2*eps]);
 for(dx=[-oled_pitch[0]/2,oled_pitch[0]/2],dy=[-oled_pitch[1]/2,oled_pitch[1]/2]) zhole(oled_xy[0]+dx,oled_xy[1]+dy,1.7,lid_t,6);
 }}
module alca(){difference(){rounded(112,80,8,8); translate([22,-eps,-eps]) rounded(68,62,6,8+2*eps); for(x=[14,98]) zhole(x,10,4.5,-eps,8+2*eps);}}
module suporte_anel(){difference(){rounded(56,56,3,3); zhole(28,28,8,-eps,4); for(x=[4,52],y=[4,52]) zhole(x,y,3.4,-eps,4);}}
module cupom(){difference(){rounded(115,65,4,lid_t); zhole(25,28,button_d,-eps,4); zhole(78,28,ring_d,-eps,4); translate([13,50,-eps]) cube([oled_window[0],oled_window[1],4]);}}
module assembled(explode=0){color([0.18,0.19,0.21]) base(); color([0.33,0.35,0.38]) translate([0,0,D+lid_t+explode]) mirror([0,0,1]) tampa(); color([0.15,0.15,0.17]) translate([44,H+8,55]) rotate([90,0,0]) alca();
 // Indicacoes visuais apenas: NAO sao pecas para impressao.
 for(i=[0,1]) color(i==0?[0.05,0.3,1]:[1,0.03,0.03]) translate([ring_x[i],ring_y,D+lid_t+0.1+explode]) linear_extrude(0.2) difference(){circle(d=ring_d-1);circle(d=ring_d-11);}
 color([0.02,0.08,0.12]) translate([oled_xy[0]-12,oled_xy[1]-7,D+lid_t+0.1+explode]) cube([24,14,0.2]);
}
if(part=="base")base(); else if(part=="tampa")tampa(); else if(part=="alca")alca(); else if(part=="suporte_anel")suporte_anel(); else if(part=="cupom")cupom(); else assembled(part=="exploded"?65:0);
