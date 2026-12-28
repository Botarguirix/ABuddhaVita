# Viabilidad: Arrest of a stone Buddha en PS Vita

Fecha: 27-12-2026. Todo medido en PC sobre la copia del usuario; **nada se ha probado aún en Vita3K ni en la consola**.
Leyenda: 📏 medido aquí · ⚠️ estimación.

## La copia
| Dato | Valor |
|---|---|
| Tienda, App ID, build, depot | Steam · 1151120 · **5830773** · 1151121 (manifest 578382085009987441) |
| Versión del ejecutable | 1.0.0.0 (archivos del 14-11-2020) |
| `arrest of a stone buddha.exe` (el de Steam) | 109.810.176 bytes · `92a1e73a8d82657a0a5c09c5ba99e430cfae67054f9a773fad91941436bd781f` |
| `data.win` (va dentro) | 23.124.004 bytes · `d57496e5d5f81e493c9f0371aba30c3d265a732a07b3265cd0c990398494cffb` |
| Señales de pirateo | Ninguna: instalada por Steam, tamaño igual al del manifiesto y `steam_api.dll` con firma válida de Valve |

El `.exe` es un paquete CAB/LZX con 60 archivos (139 MB). `cab_lzx` de `_VitaComun` los saca todos **idénticos byte a byte** 📏 (10 s en PC).

## El juego por dentro 📏
| Dato | Arrest of a stone Buddha | Ringo Ishikawa (referencia) |
|---|---|---|
| Motor | GameMaker Studio **1.4**, bytecode **16**, no YYC | GameMaker 2.3+, bytecode 17 |
| Código | 305 KiB, 475 códigos, 107 scripts | 4,8 MiB, 1357 códigos, 575 scripts |
| Objetos / salas / sprites | 91 / 16 / 283 | — |
| Funciones de GameMaker usadas | 162 | 592 |
| Shaders / extensiones | 0 / solo Steam (logros, capturas) | 1 / 2 |
| Velocidad | **30 pasos/s**; 20 en la cámara lenta de una muerte y 60 al subir al tejado hasta que acaba el giro | 60 |
| Dibujo | 320×180 → ×3 = 960×540 (2 líneas negras arriba y abajo) | 240×135 → ×4 |
| Superficies | Solo la de la pantalla | Muchas |
| Texturas | 3 páginas de 4096×4096 y 1 de 512×512: 193 MiB en RGBA | 200 MiB |
| Sonido | 33 efectos dentro (5,6 MiB) + 5 `.ogg` + 16 músicas Vorbis de 32 y 44,1 kHz | 102 MiB |
| Textos | Inglés, ruso, japonés, chino, francés, **español** y coreano | — |

## Caminos
| Camino | Trabajo | Riesgo | Se puede publicar |
|---|---|---|---|
| **A. Motor de Ringo (TFORIVita) adaptado a GameMaker 1.4** (recomendado) | Lector nuevo del formato 1.4 y sus normas; dibujo, sonido, guardado y pruebas ya hechos | Diferencias finas con GameMaker 1.4 | Sí: VPK solo con el motor |
| B. Motor de 12B6Vita (ya lee bytecode 16) | Menos en el lector, pero faltan 23 funciones, convierte datos antes de jugar y va más cargado de cosas de otros juegos | Medio | Sí, sin código traducido |
| C. Traducir la lógica a C++ | Mucho | El VPK llevaría código derivado | No |

El motor de Ringo **no abre este juego tal cual**: rechaza todo lo que no sea bytecode 17. Falta:
1. Leer imágenes PNG (Ringo usa otro formato), objetos, salas con fondos y profundidad en lugar de capas, y variables del formato 1.4.
2. Normas de 1.4: listas de dos dimensiones, condiciones sin cortocircuito, orden del paso y números `float` (ver `03_DECOMPILACION_Y_DATOS.md`).
3. 17 funciones que no aparecen por nombre; más de la mitad son otra forma de escribir una que ya está (`draw_set_colour`…). Nuevas de verdad: música por archivo (`audio_create_stream`) y letras TTF (`font_add`).

Se consultará 12B6Vita para las normas de 1.4.

## Ruta de dibujo: vitaGL
El motor ya dibuja con vitaGL y está probado en la consola. El juego no tiene shaders y pinta a 320×180. sceGxm directo obligaría a rehacer el dibujo sin necesidad medida. vkvita solo compensa si el juego ya usa Vulkan, y es GPL-3.0.

## Presupuesto
| Recurso | Límite | Previsión | De dónde sale |
|---|---|---|---|
| CPU | 33,3 ms (30 fps) | ⚠️ muy por debajo | Ringo: 5-7 ms por fotograma en pelea, a 444 MHz ✅, con 16 veces más código |
| GPU | 33,3 ms | ⚠️ holgada | Sin shaders; capas de fondo sobre 320×180 |
| RAM | 381 MiB | ⚠️ 80-110 MiB | Ringo: 76 MiB ✅; más las letras de japonés, chino o coreano (2-10 MiB, solo la que se use) |
| VRAM | 112 MiB | ⚠️ ~84 MiB | Texturas 70,1 MiB 📏 + ~14 de pantalla y motor (los de Ringo) |
| Sonido | 1 ms por fotograma | ⚠️ 0,2-1,4 ms sin optimizar | Ringo: 0,1-0,9 ms por cada 21 ms de audio ✅ = hasta 1,4 por cada 33 ms |

**Texturas sin perder ni un color 📏:** 8 bits con paleta por celda de 64×64. De 12.352 celdas, 1.244 están vacías, 10.482 caben exactas y 626 pasan de 256 colores y se guardan en color completo.

## Qué irá justo
1. **VRAM:** ~84 de 112 MiB; cabe, pero no en color completo sin comprimir (193).
2. **Sonido:** hay que medirlo pronto. Con música y muchos disparos puede pasar de 1 ms; hay recetas probadas (Fighties).
3. **Primer arranque:** sacar 139 MB y preparar 3 imágenes grandes: 2-4 minutos, una sola vez ⚠️.
4. **Fidelidad con 1.4:** es el riesgo real para la jugabilidad, no la potencia.

## 30 o 60
**Decisión del usuario: 60.** Se dibuja a 60 con la lógica a su velocidad original. Presupuesto por imagen: 16,7 ms. Lo que sigue es la recomendación anterior.

El original calcula y dibuja a 30. A 60 no habría más información: o se repite cada imagen, o se inventan las intermedias (retraso en los botones y dibujos deformados). Subir la lógica a 60 duplicaría la velocidad del juego. **Recomendado: 30 fijos, con los tramos de 20 y 60 como el original.**

## Qué se podrá publicar
Un VPK solo con el motor y un repositorio sin nada del juego. Cada persona copia su `arrest of a stone buddha.exe` de Steam y la Vita lo prepara. No hace falta convertidor de PC.

## Documentación consultada (27-12-2026)
- [vitaGL](https://github.com/Rinnegatamante/vitaGL): activo (último cambio, 18-12-2026, sobre texturas de tamaño no potencia de dos). Necesita `libshacccg.suprx`.
- [vkvita](https://github.com/DrDecki/vkvita): experimental, sin *compute*, pantalla fija 960×544, GPL-3.0.
- [DMR](https://github.com/GrapheneCt/DMR): tope de 381 MiB, probado por su autor en 3.65. [CapUnlocker](https://github.com/GrapheneCt/CapUnlocker): cuarto núcleo.
- [psp2-tooling](https://github.com/Grarak/psp2-tooling): herramientas de DevKit para Linux; no hace falta aquí.
- [VitaSDK](https://docs.vitasdk.org/): solo se leyó la portada. Las wikis de HENkaku y psdevwiki bloquean la lectura automática: para el hardware se usaron las medidas de `_VitaComun/HARDWARE_VITA.md`.

Repetir las cifras: `tools/analiza.py`, `tools/texturas.py` y `tools/memoria_tex.py` con `work/original/data.win`.
