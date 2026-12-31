// ============================================================================
//  Soporte de sobremesa para la placa LCDWIKI E32R40T (ESP32 + LCD 4" táctil)
//  Pantalla en vertical, ligeramente reclinada, con el USB-C abajo y oculto.
//
//  Tres piezas, todas se imprimen SIN soportes:
//    trasera : bandeja de la placa     (suelo sobre la cama)
//    marco   : marco frontal liso      (cara vista sobre la cama)
//    peana   : pie con paso de cable   (de pie, tal como se usa)
//  Tornillería: 4 x M3x10 desde atrás (rosca directa en el plástico del marco).
//
//  openscad -D 'pieza="trasera"' -o soporte-trasera.stl e32r40t_soporte.scad
//
//  Ejes de la caja: X ancho, Y alto (USB en -Y), Z hacia quien mira;
//  z=0 es la cara frontal del PCB. Medidas del plano y del STEP oficiales.
// ============================================================================
pieza = "montaje";   // trasera | marco | peana | montaje | despiece
placa_stl = "";      // STL de la placa, solo para las vistas
orientada = true;    // true = pieza girada como se imprime

/* [Placa] */
pcb_x = 60.88;  pcb_y = 111.11;  pcb_t = 1.60;
tal_x = 53.28;  tal_y = 104.11;          // taladros de 3,2
cristal_z = 4.05;                        // cristal sobre la cara del PCB
va_x = 55.68; va_y = 83.52;              // zona de imagen
va_cy = pcb_y/2 - 10.92 - va_y/2;        // centro de la imagen (no está centrada)
usb_z = -3.2;                            // eje del USB-C
bot_x = 15.06; bot_y = -pcb_y/2 + 3.27;  // RESET y BOOT

/* [Caja] */
holg = 0.40;  pared = 2.40;  suelo = 2.00;  radio = 5;
hueco = 6.50;                            // detrás del PCB (lo más alto: 4,70)
aire_cristal = 0.35;                     // el marco no toca el táctil
labio = 1.60;                            // grosor del marco sobre el cristal
ventana = 0.60;                          // margen alrededor de la imagen
usb_w = 14;  usb_h = 8.4;                // hueco para el cuerpo del conector
leng_h = 1.2; leng_e = 1.0;              // lengüeta que centra marco y trasera

/* [Peana] */
incl = 12;                               // grados hacia atrás
alza = 34;                               // altura de la caja sobre la mesa
canal = 18;                              // ancho del paso del cable
juego = 0.35;                            // holgura de la caja en la ranura
frente_h = 11;  frente_e = 3.2;          // reborde delantero
apoyo_h = 42;   apoyo_e = 5;             // respaldo
fondo = 120;                             // profundidad total
lado = 3.4;                              // paredes laterales
peso_d = 24.4; peso_h = 9;               // huecos para lastre (arandelas/monedas)

$fn = 64;  e = 0.01;
in_x = pcb_x + 2*holg;  in_y = pcb_y + 2*holg;
out_x = in_x + 2*pared; out_y = in_y + 2*pared;
zf = cristal_z + aire_cristal + labio;   // cara vista
zs = -pcb_t - hueco;                     // suelo interior
zb = zs - suelo;                         // cara trasera
grueso = zf - zb;

module rect(x, y, r) { offset(r) square([x-2*r, y-2*r], center=true); }
module pris(x, y, r, z0, z1) { translate([0,0,z0]) linear_extrude(z1-z0) rect(x,y,r); }
module esquinas() { for (sx=[-1,1], sy=[-1,1]) translate([sx*tal_x/2, sy*tal_y/2, 0]) children(); }
module hueco_usb() {
    translate([-usb_w/2, -out_y/2-1, usb_z-usb_h/2]) cube([usb_w, pared+holg+1, usb_h]);
}

module trasera() {
    difference() {
        union() {
            difference() {
                union() {
                    hull() {   // canto trasero achaflanado
                        pris(out_x-2, out_y-2, radio-1, zb, zb+e);
                        pris(out_x, out_y, radio, zb+1, 0);
                    }
                    pris(in_x+2*leng_e, in_y+2*leng_e, radio-pared+leng_e, -e, leng_h);
                }
                pris(in_x, in_y, radio-pared, zs, 10);
            }
            intersection() {   // pilares
                esquinas() translate([0,0,zs-e]) cylinder(d=9, h=hueco+e);
                pris(in_x+1, in_y+1, radio-pared, zb, 0);
            }
        }
        esquinas() {           // paso del M3 y avellanado a 45 grados
            translate([0,0,zb-1]) cylinder(d=3.4, h=20);
            translate([0,0,zb-e]) cylinder(d=6.6, h=2.6);
            translate([0,0,zb+2.6-2*e]) cylinder(d1=6.6, d2=3.4, h=1.6);
        }
        hueco_usb();
        for (s=[-1,1]) translate([s*bot_x, bot_y, zb-1]) cylinder(d=3.2, h=suelo+2);
        for (i=[0:6]) translate([0, 2+i*7, 0]) pris(34, 2.6, 1.25, zb-1, zs+1);
    }
}

module marco() {
    difference() {
        union() {
            difference() {
                hull() {
                    pris(out_x, out_y, radio, 0, zf-1.2);
                    pris(out_x-2.4, out_y-2.4, radio-1.2, zf-e, zf);
                }
                pris(in_x, in_y, radio-pared, -1, zf-labio);
                pris(in_x+2*leng_e+0.4, in_y+2*leng_e+0.4, radio-pared+leng_e+0.2, -1, leng_h+0.3);
            }
            intersection() {
                esquinas() cylinder(d=7, h=zf-labio+e);
                pris(in_x+0.1, in_y+0.1, radio-pared, 0, zf);
            }
        }
        hull() {               // ventana con bisel a 45 grados
            translate([0,va_cy,0]) pris(va_x+2*ventana, va_y+2*ventana, 1, zf-labio-1, zf-1);
            translate([0,va_cy,0]) pris(va_x+2*ventana+2, va_y+2*ventana+2, 2, zf-e, zf+e);
        }
        esquinas() translate([0,0,-1]) cylinder(d=2.6, h=1+zf-1.0);
        hueco_usb();
    }
}

// Lleva hijos del sistema de la caja al sitio que ocupan en la peana
y0 = 14;
module en_ranura() { translate([0,y0,alza]) rotate([-incl,0,0]) children(); }
module caja_en_peana() { en_ranura() translate([0,zf,out_y/2]) rotate([90,0,0]) children(); }
function loc(v,u) = [y0 + v*cos(incl) + u*sin(incl), alza - v*sin(incl) + u*cos(incl)];

peana_x = out_x + 2*juego + 2*lado;
module perfil() {
    base_f = y0 - (frente_e+juego)/cos(incl) - alza*tan(incl);
    p_f = loc(-juego-frente_e, frente_h);
    p_r = loc(grueso+juego+apoyo_e, apoyo_h);
    offset(1.5) offset(-3) offset(1.5) polygon([
        [base_f, -5], p_f, loc(-juego, frente_h), loc(grueso+juego, apoyo_h), p_r, [base_f+fondo-22, 13], [base_f+fondo, 9], [base_f+fondo, -5]]);
}
module cuerpo() {
    // costados redondeados en planta
    intersection() {
        rotate([90,0,90]) translate([0,0,-peana_x/2]) linear_extrude(peana_x) perfil();
        base_f = y0 - (frente_e+juego)/cos(incl) - alza*tan(incl);
        translate([0, base_f+fondo/2, 0]) pris(peana_x, fondo, 4, 0, 200);
    }
}
module peana() {
    base_f = y0 - (frente_e+juego)/cos(incl) - alza*tan(incl);
    difference() {
        cuerpo();
        // ranura de la caja
        en_ranura() translate([-out_x/2-juego, -juego, 0]) cube([out_x+2*juego, grueso+2*juego, 200]);
        // canal del conector y del cable: abierto por detrás, el cable no se enhebra
        intersection() {
            translate([-canal/2, 0, 3]) cube([canal, 300, 300]);
            en_ranura() translate([-50, -juego+0, -100]) cube([100, 300, 400]);
        }
        // lastre, por debajo
        for (s=[-1,1], k=[0:2])
            translate([s*(canal/2 + (peana_x-canal)/4), base_f+30+k*30, -e]) cylinder(d=peso_d, h=peso_h);
        // pies de goma de 10 mm en la cola
        for (s=[-1,1]) translate([s*(peana_x/2-10), base_f+fondo-10, -e]) cylinder(d=10.4, h=1);
        for (s=[-1,1]) translate([s*(peana_x/2-10), base_f+8, -e]) cylinder(d=10.4, h=1);
    }
}
module placa() { if (placa_stl != "") import(placa_stl); }

if (pieza=="trasera") translate([0,0,orientada?-zb:0]) trasera();
if (pieza=="marco")   { if (orientada) translate([0,0,zf]) rotate([180,0,0]) marco(); else marco(); }
if (pieza=="peana")   peana();
if (pieza=="montaje") { color("#3a3f47") peana(); caja_en_peana() { color("#e8762c") trasera(); color("#24272c") marco(); placa(); } }
if (pieza=="despiece") { color("#3a3f47") peana(); en_ranura() translate([0,zf,out_y/2+45]) rotate([90,0,0]) {
    translate([0,0,-28]) color("#e8762c") trasera(); placa(); translate([0,0,24]) color("#24272c") marco(); } }
