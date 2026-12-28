# Arrest of a stone Buddha PSVITA

**ULTRA IA VIBECODED!**

[Español](#español) · [English](#english)

![Mapa de controles de PS Vita / PS Vita control map](docs/controls.png)

## Español

Port no oficial de **Arrest of a stone Buddha** para PS Vita. Es un motor propio en C++ con vitaGL, no un emulador, que ejecuta los datos originales de **tu copia legal de Steam**. Aquí no hay nada del juego.

**Versión 0.1.1** · Title ID `ABUD00001` · Estado: la historia llega a los créditos en la consola, pero **todavía no la ha jugado entera una persona**.

![LiveArea del port en la consola](docs/livearea.jpg)

### Qué se ha visto
| | Dónde |
|---|---|
| Historia hasta los créditos, los ocho trabajos del modo WORK, segundo final, bar, cine, museo, tienda, farmacia, parque, casa y amante, a 60 imágenes por segundo y a la velocidad original | ✅ PS Vita (PCH-2000, 3.65), con el reloj normal (333/222 MHz). Con jugador automático y ayuda de vida y balas; la historia, en varias tandas |
| Preparación de los datos, idioma, menús, opciones del port, continuar partida | ✅ PS Vita |
| Japonés y chino | ✅ PS Vita, en el menú y dos lugares; el resto, en Vita3K |
| Logros | ✅ 2 de los 6 en PS Vita; los otros cuatro, solo en PC |
| WORK en difícil y máxima | 🖥️ Solo PC |
| Imágenes que se saltan: unas 30 en el giro del edificio al subir al tejado (3 segundos) y una cada 3 segundos en el parque. La velocidad no cambia | ⚠️ PS Vita |
| Una partida normal, sin ayudas, y escuchar el sonido | ⬜ Pendiente |

Medidas y pendientes: [docs/ROADMAP.md](docs/ROADMAP.md).

### Instalación
1. En la Vita hacen falta HENkaku o Ensō, VitaShell, `ur0:data/libshacccg.suprx` y unos 450 MB libres. No hace falta subir los relojes.
2. Descarga `ABuddhaVita-0.1.1.vpk` de [Releases](https://github.com/Botarguirix/ABuddhaVita/releases) e instálalo con VitaShell.
3. Copia `arrest of a stone buddha.exe` de tu carpeta de Steam, tal cual, a `ux0:data/abuddha/`.
4. Ábrelo. La primera vez tarda unos 3 minutos en prepararse; no lo cierres. Después, unos 10 segundos.

### Tu VPK personal
`ABuddhaVita-0.1.1-VPK-personal.zip`, también en Releases, es para Windows y no instala nada. Descomprímelo y haz doble clic en `PREPARAR.bat`:
- busca tu copia de Steam y comprueba que es la versión correcta;
- hace el VPK con **tus imágenes** de icono, arranque y LiveArea, si las pones en `imagenes`;
- deja lista la carpeta que hay que copiar a la consola.

| | VPK público | VPK personal |
|---|---|---|
| Motor | el mismo | el mismo |
| Imágenes | las del port | las tuyas, si las pones |
| Velocidad | la misma | la misma |
| Datos del juego | no lleva | no lleva |
| Se puede compartir | sí | no; la carpeta de datos, nunca |

### Controles
| Botón | Acción |
|---|---|
| Cruceta o stick izquierdo | Mover |
| R (mantener) | Apuntar |
| □ | Disparar; aceptar en los menús |
| △ | Quitar el arma (con arriba, romper un brazo) |
| START | Pausa |
| SELECT + START | Opciones del port: FPS, gatillos táctiles, imagen a 60 o a 30, logros |

Se cambian en las opciones del juego.

### Versión de Steam necesaria
| Dato | Valor |
|---|---|
| Juego | Arrest of a stone Buddha (Steam, App ID 1151120) |
| Build | 5830773 |
| Archivo | `arrest of a stone buddha.exe`, 109.810.176 bytes |
| SHA-256 | `92a1e73a8d82657a0a5c09c5ba99e430cfae67054f9a773fad91941436bd781f` |

```powershell
Get-FileHash "arrest of a stone buddha.exe" -Algorithm SHA256
```

### 🤖 Proyecto 100 % «vibecoded»
**Todo** (código, herramientas, pruebas y documentación) lo ha escrito una IA con Claude Code. El usuario dirige, eligió las imágenes y presta la consola. Puede haber errores que nadie haya revisado a mano.

| Modelo de IA | Uso |
|---|---|
| **Claude Opus 5.6** (Anthropic) | Modelo principal: diseño, código, pruebas en la Vita, documentación |
| **Claude Sonnet 5.6** (Anthropic) | Parte del trabajo |

### ⚠️ Aviso legal
- **Este proyecto no apoya ni facilita la piratería.** Hace falta tu propia copia. No pidas ni compartas archivos del juego.
- El repositorio y el VPK no llevan código, gráficos, música ni textos del juego. El VPK no funciona solo.
- *Arrest of a stone Buddha*, su nombre y sus personajes son de sus autores. Las imágenes del icono y la LiveArea se hicieron aparte y no salen de los archivos del juego.
- Proyecto de aficionados, gratuito y sin relación con los autores, Steam ni Sony.

### Compilar
- **Vita** (VitaSDK con vitaGL): `cmake -S . -B build/final -G Ninja -DVITA=ON -DRAPIDA=OFF && ninja -C build/final` → `musgo.vpk`
- **PC** (MSYS2 UCRT64, SDL2, libvorbis): `cmake -S . -B build/pc -G Ninja && ninja -C build/pc musgo`
- **Lo que se adjunta a una release:** `python -I tools/haz_publico.py`

### Créditos
- Yeo, autor del juego.
- El motor parte de [TFORIVita](https://github.com/Botarguirix/TFORIVita).
- [VitaSDK](https://vitasdk.org/), [vitaGL](https://github.com/Rinnegatamante/vitaGL) (Rinnegatamante), libvorbis, FreeType y libpng.
- Letra de la carga: VT323, de Peter Hull (SIL Open Font License 1.1).

Código con licencia [MIT](LICENSE). Más: [datos](docs/DATA.md) · [pruebas](docs/TESTING.md) · [viabilidad](docs/VIABILIDAD.md).

## English

Unofficial PS Vita port of **Arrest of a stone Buddha**: a custom C++ engine on vitaGL (not an emulator) that runs the original data from **your own legal Steam copy**. Nothing from the game is included.

**Version 0.1.1** · Title ID `ABUD00001` · Status: the story reaches the credits on the console, but **no person has played it from start to finish yet**.

**Seen on a real Vita** (PCH-2000, 3.65, stock 333/222 MHz clocks): the whole story, all eight WORK jobs, the second ending and the optional places at 60 frames per second and original game speed, played by an automated pilot with health and ammo help; Japanese and Chinese in the menu and two places. A few frames are skipped in the 3-second building rotation when climbing to the roof (about 30) and in the park (one every 3 seconds). **Seen only on PC:** the two harder WORK difficulties and four of the six achievements. **Pending:** a normal playthrough and a person listening to the sound.

### Install
1. You need HENkaku or Ensō, VitaShell, `ur0:data/libshacccg.suprx` and about 450 MB free. No overclock needed.
2. Install `ABuddhaVita-0.1.1.vpk` from [Releases](https://github.com/Botarguirix/ABuddhaVita/releases) with VitaShell.
3. Copy `arrest of a stone buddha.exe` from your Steam folder, as is, to `ux0:data/abuddha/`.
4. Launch it. The first time takes about 3 minutes; do not close it. Later launches take about 10 seconds.

### Your personal VPK
`ABuddhaVita-0.1.1-VPK-personal.zip` (Windows, nothing to install): unzip it and double-click `PREPARAR.bat`. It checks your Steam copy, builds a VPK with **your own images** if you put them in `imagenes`, and prepares the folder to copy to the console. Same engine and same speed as the public VPK. Do not share the output.

### Controls
D-pad or left stick: move · R (hold): aim · □: shoot, accept · △: disarm (with up, break an arm) · START: pause · SELECT + START: port options.

### Required Steam version
App ID 1151120, build 5830773. `arrest of a stone buddha.exe`, 109,810,176 bytes, SHA-256 `92a1e73a8d82657a0a5c09c5ba99e430cfae67054f9a773fad91941436bd781f`.

### 🤖 100% vibecoded
**Everything** (code, tools, tests, documentation) was written by AI with Claude Code: **Claude Opus 5.6** (main model) and **Claude Sonnet 5.6** (part of the work), by Anthropic. The user directs, chose the images and lends the console. There may be mistakes nobody has reviewed by hand.

### ⚠️ Legal
This project does not support piracy: you need your own copy; do not ask for or share game files. The repository and the VPK contain no code, graphics, music or text from the game. *Arrest of a stone Buddha*, its name and characters belong to their authors. The icon and LiveArea images were made separately and do not come from the game files. Free fan project, not affiliated with the authors, Steam or Sony. Code under the [MIT](LICENSE) license.
