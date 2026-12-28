#!/bin/sh
# hoja.sh salida.png columnas: junta las fotos de Vita3K en una hoja, por orden de tiempo
export PATH=/c/msys64/ucrt64/bin:$PATH; cd /d/Proyectos/ABuddhaVita/work/pruebas; ls v3k_foto_*.png | sort -t_ -k3 -n | sed "s/.*/file '&'/" > l.txt; n=$(wc -l < l.txt)
ffmpeg -v error -y -f concat -safe 0 -i l.txt -vf "crop=960:544:8:31,scale=${3:-480}:-1,tile=$2x$(( (n+$2-1)/$2 )):padding=3:color=red" -frames:v 1 $1; rm l.txt
