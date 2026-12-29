# Arrest of a stone Buddha PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🖥️ solo en PC (Vita3K incluido; se indica) · ⬜ pendiente.
Orden pedido por el usuario: **completo en Vita3K primero, consola después.**

## Qué falta
| Lo puede hacer la IA | Solo el usuario | Abierto |
|---|---|---|
| Fuentes en el menú | Jugar una partida y escuchar el sonido | — |

## Hitos
| # | Hito | Estado |
|---|---|---|
| H0 | Copia comprobada, juego medido y ruta propuesta ([VIABILIDAD](VIABILIDAD.md)) | 🖥️ |
| H1 | El motor lee el juego 1.4: logos, idioma, título, opciones y controles | 🖥️ Vita3K |
| H2 | Tutorial, primera misión, disparos, muerte y reinicio | 🖥️ Vita3K |
| H3 | En PC: historia completa, los dos finales, pausa, guardar y continuar, modo WORK (8 trabajos en las 3 dificultades), cafés, cine, museo, tienda, casa, amante y parque | 🖥️ PC, con jugador automático y ayuda de vida y balas |
| H4 | Vita3K propio en `work/vita3k/`: arranca y prepara los datos desde el `.exe`, y se recupera si se corta a medias | 🖥️ Vita3K |
| H5 | Vita3K: juego completo, sin errores y con todos los idiomas | 🖥️ Vita3K, con jugador automático y ayuda de vida y balas. En Vita3K solo se han hecho dos trabajos del modo WORK, uno de ellos entero |
| H6 | Vita: arranca y prepara los datos (3 min 9 s, solo la primera vez); imagen y mandos. El sonido corre sin cortes medidos; falta escucharlo una persona | ✅ |
| H7 | Vita: 60 fps a la velocidad original, con memoria, sonido y núcleos medidos, **con el reloj normal (333/222)** | ✅ historia hasta los créditos y la playa del modo WORK (la escena más cargada) |
| H8 | Vita: partida completa jugada por una persona | ⬜ |
| H9 | Publicación 0.1.0: VPK solo con el motor y herramienta del VPK personal | ✅ |
| H10 | Vita: los ocho trabajos WORK, los dos finales, los lugares opcionales, japonés y chino | ✅ con jugador automático y ayudas; 4 de los 6 logros y las dificultades altas de WORK, solo en PC |
| H11 | Publicación 0.1.1: letras japonesas y chinas sin tirones, LiveArea nueva e imagen de carga | ✅ |
| H12 | Publicación 0.1.2: sin imágenes perdidas al subir al tejado ni en el parque | ✅ |
| H13 | Publicación 1.0.0: los textos de la historia siguen al idioma elegido | ✅ |

## Piezas del motor
| Pieza | Estado |
|---|---|
| Sacar los 60 archivos del `.exe` con `cab_lzx` (idénticos) | 🖥️ |
| Lector del formato 1.4 (objetos, salas, variables, imágenes PNG) | 🖥️ |
| Normas de GameMaker 1.4 (orden del paso, profundidad) | 🖥️ |
| Texturas: 61 MiB en 8 bits. En 626 celdas los colores se aproximan; solo 15 puntos se alejan más de 8 tonos. Exactas: por hacer | 🖥️ |
| Dibujo de la sangre unido al de los cuerpos: la escena más cargada baja de 430 piezas a 86. En PC, 79 imágenes comparadas: iguales salvo el cartel de logro | 🖥️ Vita3K |
| 60 imágenes por segundo sin cambiar la lógica (`gfx::graba/ancla/repinta`) | 🖥️ |
| Música y sonido: volcados a archivo en PC, sin cortes; las 16 pistas se pueden leer. Mezcla rápida, comprobada igual que la anterior. Falta escucharlos una persona | 🖥️ |
| Letras TTF: japonés y chino vistos en menús, avisos y diálogos. El coreano no se puede elegir en el original | 🖥️ Vita3K |
| Mandos, con los botones de la Vita en los avisos del juego | 🖥️ Vita3K |
| Partidas seguras (escribir aparte y sustituir al final); probado con escrituras cortadas | 🖥️ PC |
| Logros locales: los 6, con aviso y lista. «Sin límite» sale junto con «Sangre fría»: el original mira la misma columna | 🖥️ PC; lista vista en Vita3K |
| Pantalla de carga con imagen, barra y versión; errores claros si falta el `.exe` o no es el bueno. Icono y LiveArea con las imágenes del usuario (`vita/arte/`, `tools/make_livearea.py`) | 🖥️ Vita3K (errores, solo PC) |
| Pantalla inicial con volumen e idioma: no aplica, el juego no abre con un menú de configuración y ya trae la de idioma | — |
| Fuentes a elegir en el menú del port (norma común de los ports, 14). Extra: después de ver el juego en la consola | ⬜ |
| Herramienta del VPK personal (`tools/personal/`): probada en PC con copia buena, copia mala y con imágenes propias; su VPK, instalado y abierto en la Vita. No probada en otro PC | ✅ |
| Dos VPK: `musgo.vpk` (jugar, ABUD00001) y `musgo_pruebas.vpk` (ABUD00002). El de jugar ignora las opciones de prueba | 🖥️ Vita3K |

## Última build
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | Sonido/fotograma | Núcleos 0/1/2/3 | fps | Relojes | Estado |
|---|---|---|---|---|---|---|---|---|
| 28-12-2026 (a) | `build/final/musgo.vpk`, SHA `9535dc26…` (ya sustituida) | sin medir; montón 13 MiB, vitaGL 94 + 17 MiB | 87 MiB, sin crecer en 46 min | media 0,22 ms por bloque de 21 ms, peor tramo 0,35; picos de hasta 26, tres por encima de 21 | sin medir | 30,06 pasos/s, un tramo a 28,5; 2.332 imágenes intermedias saltadas | los de Vita3K | 🖥️ Vita3K, historia entera, 0 errores |
| 28-12-2026 (b) | `build/final/musgo.vpk`, SHA `b2955afb…` (la actual) | sin medir; montón 11 MiB, vitaGL 94 + 17 MiB | 87 MiB | media 0,12-0,24 ms; pico 4,2 | sin medir | 30,0 pasos/s, 0 saltadas desde el segundo 150 | los de Vita3K | 🖥️ Vita3K, un trabajo WORK entero; la historia entera, solo en PC |
| 28-12-2026 (c) | `musgo_pruebas.vpk` `49e6245c…`, `290e0404…` y la siguiente (motor de 1.857.864 bytes) | en uso: montón 12 MiB + vitaGL 36 MiB; reservado casi todo a propósito (quedan libres 7 MiB) | 77 MiB | media 0,3-0,77 ms por bloque de 21 ms; pico 2,7 | media 21/13/2/20 %, máximo 46/16/2/34 % | 30,02 pasos/s; 0 perdidas de 49.200 en los 14 min finales | **333/222, GPU 111** | ✅ PS Vita PCH-2000: historia hasta los créditos en tres tandas con versiones sucesivas |
| 28-12-2026 (d) | `musgo.vpk` `c9f8b090…` y `musgo_pruebas.vpk` `f1eb4425…` (mismo motor que la 0.1.0, con otro número de versión) | en uso: montón 11 MiB + vitaGL 36 MiB | 77 MiB | media 0,58 ms por bloque de 21 ms; pico 1,8 | media 33/13/2/21 %, máximo 57/15/2/35 % | 30,02 pasos/s; 0 perdidas de 15.600, con 275 cosas en pantalla | 333/222, GPU 111 | ✅ PS Vita. Medido con `d96613d1…`: mismo motor, solo cambió después la LiveArea |
| 28-12-2026 (e) | 0.1.1 | en uso: montón 11 MiB (20 en japonés y chino) + vitaGL 36 MiB | 77-78 MiB | media 0,27-0,67 ms por bloque de 21 ms; pico 2,3 | media 27/13/2/23 %, máx. 66/17/2/36 | 30,0 pasos/s; 0 perdidas salvo tejado y parque | 333/222 | ✅ Vita |
| 28-12-2026 (f), mismo motor que la 0.1.2 | `musgo.vpk` `d46cc9e3…` y `musgo_pruebas.vpk` `f907bec6…` | en uso: montón 11 MiB + vitaGL 36 MiB | 77 MiB | media 0,27-0,65 ms por bloque de 21 ms; pico 1,95 | media 27/14/2/25 %, máx. 67/15/2/31 | 30,0 pasos/s; **0 perdidas**: tejado (antes 35), parque 0 de 1.200 (antes 5) y 8.º trabajo WORK 0 de 19.200. El 5.º trabajo entero, 0 de 13.200, con la compilación anterior (solo cambia un margen de dibujo) | 333/222 | ✅ Vita |

## Cambios respecto al original
- Imagen a 60 con posiciones intermedias (se apaga en SELECT + START: «30 original»). La lógica y la imagen final de cada paso coinciden con la versión sin este añadido.
- **Cambiado a petición del usuario (28-12-2026, en la 1.0.0):** los textos de la historia siguen al idioma elegido en el momento (`runner/main.cpp`, `idiomaAlDia`). En el original seguían en el anterior hasta reiniciar o salir de Opciones por «salir». ✅ Vita: pantalla del primer arranque y ayudas en español; 0 imágenes perdidas de 6.000, VRAM 79 MiB, montón 31 MiB, sonido máx. 0,20 ms, núcleos 34/12/2/24 %, 333/222.
- Los lugares 24, 49 y 50 no tienen datos en el original: solo cielo.
- Los avisos nombran los botones de la Vita en vez de los de Xbox.
