# Pruebas

- **PC:** `build/pc/musgo "<ruta>/data.win" [--sala N] [--pasos N] [--cada N --captura f.bmp] [--mando "300=CUAD:4,900=DER:60"]`.
- **Jugador automático:** `--piloto 1|2|3` juega la historia (`runner/piloto.h`). 1 sin ayudas; 2 con vida y balas; 3, además, adelanta la espera en casa. Demuestra que se puede terminar, no que la dificultad esté bien.
- **Rutas:** `--ruta` va a un lugar y hace cosas; `tools/lugares.sh` y `tools/work.sh 0|1|2` recorren lo opcional y el modo WORK.
- **Misma lógica:** `RM_HUELLA=100` fija el azar y escribe una huella del estado cada 100 pasos; dos versiones deben dar lo mismo.
- **Misma imagen:** `python tools/compara.py A B` compara las capturas de dos pruebas.
- **En la Vita:** el paquete de pruebas (`musgo_pruebas.vpk`, ABUD00002) lee opciones de `ux0:data/abuddha/prueba.txt`, una por línea. El público las ignora. `python tools/cuenta.py registro.txt` resume imágenes perdidas, núcleos, sonido y memoria.
- **Comparar dibujo:** `--escala 2|3`, `--celdas 0|1`, `--capas 0|1|2|3`, `--repite 0|1`.

Los guiones `.sh` llevan rutas del equipo donde se hicieron: hay que cambiarlas.
