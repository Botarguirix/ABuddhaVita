#!/bin/sh
# Prueba en PC: tira.sh nombre pasos cada "mando" [opciones]. Deja el registro y una hoja con las capturas en work/pruebas/
export PATH=/c/msys64/ucrt64/bin:$PATH; cd /d/Proyectos/ABuddhaVita; n=$1; p=$2; c=$3; m=$4; shift 4; d=work/pruebas/$n; mkdir -p $d; rm -f $d/c.bmp*; rm -rf "$d/partida"
export RM_SOLO=1 RM_FALTAS=1 RM_PARTIDAS=${RM_PARTIDAS:-D:/Proyectos/ABuddhaVita/$d/partida}
timeout 55 build/pc/${EXE:-musgo}.exe work/original/data.win --pasos $p --cada $c --captura $d/c.bmp --mando "$m" "$@" > $d/reg.txt 2>&1; echo "salida $?"
ls $d/c.bmp_*.bmp | awk '{print "file '"'"'" $0 "'"'"'"}' | sed 's|work/pruebas/[^/]*/||' > $d/l.txt; ffmpeg -v error -y -f concat -safe 0 -i $d/l.txt -vf "scale=480:272:flags=neighbor,tile=4x4:padding=4:color=red" -frames:v 1 $d/hoja.png
grep -v "\[lento\]\|\[inst\]" $d/reg.txt | cut -c1-260 | tail -40
