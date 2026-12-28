#!/bin/sh
# Prueba en PC lo opcional de los dias de paz: farmacia, bar, cine, museo, tienda, casa, amante, parque y los dos finales. lugares.sh [nombre...]
cd /d/Proyectos/ABuddhaVita
MIRA='ARR*12;ARR+CUAD*2'   # mirar al frente y hablar
r(){ n=$1; t=$2; sh tools/tira.sh lug_$n 40000 ${CADA:-150} "" --piloto 3 --limite 9000 --ruta "$t" > /dev/null 2>&1; echo "== $n: $(grep -a '\[ruta\]\|ATASC\|  *[0-9]*  [a-z]' work/pruebas/lug_$n/reg.txt | grep -a 'ruta\|ATASC' | sed 's/^ *[0-9.]* //;s/sala rm_//' | cut -c1-330)"; }
farmacia(){ r farmacia "L7,12,60;Vobj_stats_10.pills=0;X180+;E;$MIRA;W40;E;CUAD;W90;E;$MIRA;W40;CUAD;W60;E;X200-;W30;E"; }
bar(){ r bar "L8,14,200;E;Vobj_stats_10.cigarettes=0;X300+;$MIRA;W80;E;CUAD;W500;E;$MIRA;W80;CUAD;W500;E;CUAD;W300;E;ABA;W200;E"; }
cine(){ r cine "L10,13,80;E;X125+;$MIRA;W40;E;CUAD;W90;E;X258+;$MIRA;W40;E;CUAD;W60;E;L17,14,40,1;W60;E;X150+;ABA;W100;E;W3600;E;W3600;E;ARR;W60;E"; }
museo(){ r museo "L48,12,60;E;X175+;W30;E;IZQ*6;W10;X100+;$MIRA;W40;E;CUAD;W90;E;X300+;E;X428+;ABA;W60;E;ARR;W90;E;X800+;E"; }
tienda(){ r tienda "L19,12,60;E;X85+;$MIRA;W100;E;CUAD;W200;E;X170+;$MIRA;W150;E;CUAD;W200;E"; }
casa(){ r casa "L6,12,200;E;X265+;$MIRA;W30;X290+;$MIRA;W60;E;CUAD*20;W60;ABA;W60;E;X178+;ABA;W90;E;ARR;W90;X112+;ABA;W90;E;ARR;W90;X60+;ABA;W60;E;ARR;W30;TRI;CIRC*30;W30;E;R*40;W30;E"; }
amante(){ r amante "L9,12,385;W200;E;ARR;W90;E;X245+;ABA;W90;E;ARR;W90;E"; }
parque(){ r parque "L11,12,300;W200;E;CUAD;W60;E;X330+;ABA;W90;E;CIRC*30;W30;ARR;W90;E;L15,12,100;W100;E;L47,12,100;W100;E"; }
final2(){ r final2 "Vobj_stats_10.month=11;Vobj_stats_10.day=30;Vobj_stats_10.final_day=7;L6,12,335;W60;E;R*400;E;W200;E;W400;E"; }
final1(){ r final1 "Vobj_stats_10.month=11;Vobj_stats_10.day=30;Vobj_stats_10.final_day=7;L6,12,335;W60;E;R*120;R+CUAD*4;R*10;E;W400;E"; }
vodka(){ r vodka "L8,14,200;X330+;$MIRA;W80;E;CUAD;W300;E;CUAD;W300;E;L8,20,200;W30;X288+;ABA;W400;E;CUAD;W500;E;CUAD;W300;E"; }
for x in ${*:-farmacia bar cine museo vodka tienda casa amante parque final1 final2}; do $x & k=$((k+1)); [ $((k%4)) = 0 ] && wait; done; wait
