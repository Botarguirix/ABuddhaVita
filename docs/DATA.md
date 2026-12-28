# Datos del juego

Solo hace falta `arrest of a stone buddha.exe` de Steam, sin tocar, en `ux0:data/abuddha/`. Tamaño y SHA-256, en el [README](../README.md#versión-de-steam-necesaria).

1. El `.exe` es un paquete CAB/LZX. La Vita saca de él los archivos del juego (`comun/cab.cpp`), sin el ejecutable ni las DLL.
2. Prepara las imágenes grandes en 8 bits con una paleta por celda de 64×64 y las guarda en `cache/`.
3. Todo queda en `ux0:data/abuddha/`: datos, `partidas/`, `cache/` y `registro.txt`.

Si se corta a medias, vuelve a empezar solo. Para repetirlo, borra `preparado.txt` y `cache/`. Las partidas no se tocan.
Colores: en 626 celdas pasan de 256 y se aproximan; solo 15 puntos se alejan más de 8 tonos.
