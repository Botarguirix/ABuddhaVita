#!/bin/sh
# work.sh DIF: los 8 trabajos del modo WORK seguidos sobre la misma partida, en PC. DIF 0 normal, 1 dificil, 2 maxima. Parte de una partida terminada (work/pruebas/h2/partida)
cd /d/Proyectos/ABuddhaVita; f=$1; P=D:/Proyectos/ABuddhaVita/work/pruebas/part_wd$f; rm -rf $P; mkdir -p $P; cp work/pruebas/h2/partida/* $P/
for t in ${2:-0 1 2 3 4 5 6 7}; do D=""; for k in $(seq 1 $t); do D="$D,$((520+k*12))=DER:3"; done; E=""; for k in $(seq 1 $f); do E="$E,$((645+k*12))=DER:3"; done
RM_PARTIDAS=$P sh tools/tira.sh wd$f 40000 4000 "200=CUAD:4,360=ABA:4,390=ABA:4,420=CUAD:4$D,640=ABA:4$E,700=ABA:4,730=CUAD:4" --piloto 2,750 --limite 9000 > /dev/null 2>&1
echo "dif $f trabajo $((t+1)): $(grep -a 'FIN\|ATASC\|logro\]\|avisos dist' work/pruebas/wd$f/reg.txt | cut -c9-110 | tr '\n' '|')"; done
