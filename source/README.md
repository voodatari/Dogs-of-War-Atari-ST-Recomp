# Dogs of War – native C source for Windows and Linux (`source/`)

This is the whole program of the Windows/Linux port of *Dogs of War* (Atari ST, Pera Putnik's HAGA version): the game's own 68000 code translated to **C**
(one C function per game routine, with the original instruction in a comment, named registers, variables and hardware registers, and `if` / `else` /
`do … while` structures instead of jumps), plus native Windows and Linux hosts. Windows uses OpenGL and native audio/input; Linux uses SDL2.

> The game is abandonware. `generated/` is the translation of the game's program into C, and the executable contains it.

## Layout

```
source/
  build.bat, build.ps1   Windows build (Zig, MinGW-w64 gcc or clang)
  build-linux.sh         Linux x86-64 build (GCC/Clang, pkg-config, SDL2)
  build-mac.sh           macOS Apple Silicon build (clang, SDL2.framework); package-mac.sh makes DogsOfWar.app
  mac/README-macOS.txt   how to open the Mac app and where the game files go (goes in the Mac ZIP)
  generated/             the game: game_XXXX.c (one C function per routine), game.h, globals.h, dispatch.c
  runtime/               the "machine" around the game code
    cpu.h                registers, flags, macros (CALL, RTS, SETW, FL_*, COND, HOOK, IDLE_*...)
    machine.c            memory, STE I/O (video, MFP, YM2149, keyboard), interrupts, context switch (fibers)
  host/                  shared game host and Windows backend
  port/                  POSIX/Windows portability layer, SDL2 Linux backends and portable 2-D library (ui2d)
                         that draws the menus (rasteriser + stb_truetype + embedded Noto Sans)
  thirdparty/            vendored open-source code and its licences: minimp3, stb_vorbis, stb_truetype, Noto Sans
                         (see thirdparty/THIRD_PARTY.md)
```

## Build

### Windows

1. Install a C compiler and put it in the `PATH`: [Zig](https://ziglang.org/download/) (`zig cc`), MinGW-w64 (`gcc`) or LLVM `clang`. To use another one set `CC`
   (for example `set CC=C:\tools\zig\zig.exe cc`).
2. Run `build.bat` (incremental and parallel). It writes `..\build\dowport.exe`; `build.bat -Out some\folder` builds somewhere else, `-Clean` rebuilds everything.
3. To create distributable Windows ZIP packages in `..\dist\`, run `powershell -NoProfile -ExecutionPolicy Bypass -File package-windows.ps1` from this folder.

### Linux x86-64

On Debian/Ubuntu install `build-essential pkg-config libsdl2-dev libgl-dev`, then run `bash build-linux.sh`. The script writes
`../build/dowport` by default, alongside the game data and asset folders. Set `CC=clang` or `OUT=/path/to/output`
to select a compiler or output folder. SDL2 supplies windowing, keyboard/gamepad input and audio; OpenGL 3.3 is
required for video and supplies the same built-in CRT presets and external RetroArch `.glsl` shaders available in
the Windows build. If the required OpenGL context cannot be created, Linux reports the error instead of silently
starting without CRT and external-shader support. SDL selects an available audio backend automatically; desktop
Linux normally uses its PulseAudio-compatible service (including PipeWire), while systems without it can use
another SDL backend such as ALSA. Set `SDL_AUDIODRIVER` only to override SDL's selection.
To package the Linux AppImage after building, run `bash package-linux.sh` from `source/`. The AppImage can read either
`DOW` (Pera Putnik's HDD conversion, CRC32 `6703B50F`) or
`Dogs of War (1989)(Elite)[cr Replicants][t].st` (CRC32 `F6E84D7A`) from
`$XDG_DATA_HOME/dogs-of-war/original/` (normally `~/.local/share/dogs-of-war/original/`) or its bundled
`original/DOW` by default; set `DOW_ORIGINAL_DIR` to use another folder. It includes the Linux executable, SDL2,
replacement graphics, languages, music, shaders, defaults and documentation; OpenGL, graphics drivers and other
system libraries remain host dependencies. Writable settings and saves use XDG configuration directories, while
generated graphics go under XDG data directories.

To create the two standalone Linux `.tar.xz` packages instead, run `bash package-linux-tar.sh` from `source/`.
They include SDL2 and a launcher; the host still supplies graphics, audio-server and system libraries.

### macOS (Apple Silicon)

With the Xcode command line tools and the official `SDL2.framework` (from `SDL2-2.32.x.dmg` of libsdl.org) in
`../mac-deps/` (or `SDL2_FW`), run `bash build-mac.sh` (writes `../build-mac/dowport`) and then `bash package-mac.sh`,
which makes `DogsOfWar.app` (SDL2 inside, ad hoc signature) and `../dist/Dogs-of-War-Atari-ST-Recomp-for-macOS-arm64.zip`
from it and the support files of `../build/`. The releases are built by `../.github/workflows/mac.yml`. macOS only has
the OpenGL core profile: `port/video_sdl.c` asks for it and adapts the external shaders when they are loaded. Everything
that is only for the Mac is between `#ifdef __APPLE__`, so the Windows and Linux programs do not change. Not yet tested
on a real Mac.

### RecompLauncher

`../recomplauncher.json` goes at the top of every package. The launcher starts the program with `--game=<file>` (the
`DOW` file or the `.st` image; any other file ends with exit code 3) and `--amiga=<file>`, and sets
`RECOMPLAUNCHER_DATA`, where options, saves, `error.log` and the graphics dump then go. Without them nothing changes.

## Run

For the Windows executable and a standalone Linux build, put one data file directly in the existing **`original`**
folder next to the executable (`dowport.exe` on Windows, `dowport` on Linux). The Linux AppImage can read either
supported data file from `$XDG_DATA_HOME/dogs-of-war/original/` (normally `~/.local/share/dogs-of-war/original/`)
or its bundled `original/DOW` by default; set `DOW_ORIGINAL_DIR` to use another folder.

- Hard-disk data: name the file `DOW` (no extension); reference CRC32 `6703B50F`. It is Pera Putnik's HDD conversion, from the `FILES` folder of his hard-disk version.
- Replicants disk image: `Dogs of War (1989)(Elite)[cr Replicants][t].st`; CRC32 `F6E84D7A` (829,440 bytes). Put it directly in `original/`. Detection uses the CRC, so another `.st` filename with the same CRC also works.

If both are present, `original/DOW` takes priority. The disk image is read directly; no replacement `DOW` is created. The first start prepares by itself,
in a few seconds, `assets/original/` (the graphics dump, see below). Everything else (options, saves, music,
shaders, graphics packs) is described in the README of the release.

Developer environment variables (only with `DOW_TEST=1`, nothing is saved to `options.json`): `DOW_STATE=file.dows` start from a snapshot, `DOW_SECONDS`, `DOW_SHOTS=dir` +
`DOW_SHOT_EVERY`, `DOW_KEYS="t:scancode,..."`, `DOW_JOYSEQ="t:bits,..."`, `DOW_MSEQ="t:open|close|up|down|left|right|enter,..."`, `DOW_NOINPUT`, `DOW_GRAFICO=pack`,
`DOW_SONIDO=0`, `DOW_AIM=<J_* bits>` (+ `DOW_AIM_FROM`, `DOW_AIM_TO`: right stick pushed by script), `DOW_MASKH=<height>` (pretend the picture is that tall: checks the resolution-independent phosphor mask), `DOW_AUTOMISSION=<mission value>` (goes into that mission from the map and plays a twin-stick script; use with `DOW_PLAYERLOG=1`). Graphics dump: `DOW_NODUMP=1` (do not make it at start-up), `DOW_DUMP_OUT=dir` (make it there and exit), `DOW_DUMP_SHOTS=dir` (screenshots of the scripted play), `DOW_DUMP_MISSIONS=n`.

## How to read the generated code

```c
/* 0091E0  wait_two_vbl */
void wait_two_vbl(void)
{
    if (resume_pc) goto resume_dispatch;                 /* loaded state / dynamic jump: see the end of the routine */
    do {
        BUDGET_CHECK(0x91E0U);
        /* 0091E0  tst.w  $26e(a5) */
        /* 0091E4  beq  $91ec */
        IDLE_EVERY(0x91E0U);
        if (rd16(V_026E) != 0) {
            wr16(HW_PALETTE, 0);                             /* 0091E6  move.w  #$0,$ff8240.l */
        } else {
            SETW(d1, d1 | (d0 & 0xFFFF));                    /* 0091EC  or.w  d0,d1 */
        }
        /* 0091EE  tst.w  $1df2(a5) */
        /* 0091F2  bpl  $91e0 */
    } while ((int16_t)rd16(V_1DF2) >= 0);
    ...
```

* **One C function = one game routine.** `bsr`/`jsr` are C calls (`CALL(name, return_address)`) and `rts` is `RTS()` (`return`). The return address is also
  pushed on the emulated stack, because the game reads and writes that stack and the RAM must end up identical to the Atari's.
* **Registers**: `d0..d7`, `a0..a6`, `a7` (stack) are 32-bit global variables. A `move.w` only changes the low part: `SETW(d0, value)`; `SETB` for bytes.
  The flags are `fx fn fz fv fc` and are only computed where someone reads them afterwards; most comparisons are merged with their jump: `cmp.w #$fffc,$a(a0)` + `beq` is
  `if (rd16(a0 + 0xA) == 0xFFFC)`.
* **Memory**: `rd8/rd16/rd32(addr)` and `wr8/wr16/wr32(addr, value)` (big-endian, like the 68000). `V_xxxx` are global variables of the low RAM (the game uses `a5`
  as base and it is always 0: `d(a5)` is simply the address `d`), `HW_xxxx` hardware registers (palette, YM2149, MFP, keyboard).
* **Comments**: the original instruction (`/* 00B0C6  tst.w  $26(a6) */`) goes with every line of C; the ones that are merged carry both comments.
* **Jumps**: what could be structured is `if`/`else`/`do…while`/`for(;;)`; the rest are `goto L_xxxxxx`. The labels used only for resuming stay
  at the end of the routine, in `resume_dispatch:` (it allows loading a saved state in the middle of a call, and computed jumps).
* **Yielding control** (`BUDGET_CHECK`, `HOOK`, `IDLE_*`, `SOFT`): points where the game hands control back to the host — for example the VBL wait —; they are in `runtime/cpu.h`.
  The game runs in a Windows fiber or Linux `ucontext` coroutine (`machine.c`), so every routine is a normal C function with its call stack.
* **Non-local returns**: some routines return "higher up" than usual (they discard their return address and do `rts`). Every `CALL` checks that the popped address
  is the expected one and, if not, the calling routine also ends (`CHECK_NONLOCAL`).
* **Patches**: `g_cpu.patch[0]` (immunity: `player_start_death` returns at once) and `g_cpu.patch[1]` (enemy script fix) are alternatives of an instruction.
* **Edit it freely**: the file `generated/` is the source from now on. To name a routine or a variable, rename it there
  (and in `game.h` / `globals.h`).

## Host (`host/`)

| file | role |
|---|---|
| `tos.c`, `hooks.c`, `state.c`, `boot.c` | mini-TOS (GEMDOS/BIOS/XBIOS), VBL scheduler (timer B palette zones, timer C music, timer A samples, keyboard), host hooks, machine snapshots (`.dows`), start-up state (`boot.c`: what the original loader leaves in memory, built from the game files) |
| `scene.c`, `sprites.c`, `level.c` | scene capture (units → sprites decoded from the game's tables and validated against what the game draws), vertical level maps for graphics packs |
| `render.c`, `present.c` | frame composition at the monitor rate (interpolation, enemy filters, scroll fix) |
| `ym.c`, `mixer.c`, `mp3.c`, `audioout.c` | YM2149, 4-bit sample mixer (multichannel + stereo pan), music decoding with the vendored open-source decoders in `../thirdparty/` (MP3 via minimp3, OGG via stb_vorbis, WAV via a built-in reader; music packs), Windows waveOut/WASAPI or Linux SDL2 audio |
| `lang.c` | language files (`data/languages/*.xml`) and `tr(id)`, used by every text of the menus |
| `video.c`, `../port/video_sdl.c`, `menu.c`, `input.c`, `cfg.c` | Windows OpenGL or Linux SDL2 software window, options menu drawn with the portable `../port/ui2d.c` library, keyboard/gamepad with redefinable keys and buttons and twin-stick aiming, `options.json` |
| `../amiga/amiga_music.c`, `amiga_disk.c`, `dwam_*.c` | the music of the player's own Amiga disk: `amiga_disk.c` finds the sound driver in an `.adf` or a WHDLoad `.lha` (with a small LH5 decoder, recognised by CRC32); `dwam_*.c` is that driver translated from the 68000 to C (generated like the Atari code, with a private `cpu.h` and an Amiga memory of its own); `amiga_music.c` emulates the four Paula voices and steps the driver at the CIA rate |
| `padmap.c`, `padmap_backend.h`, `padmap_ui2d.c` | the picture of the pad in the Controls tab: portable core (layout and texts) + drawing backend (ui2d at 3x, so it draws the same on any OS; another system writes its own `padmap_<backend>.c`) |
| `gfxpack.c`, `dump.c`, `png.c` | graphics packs, the graphics dump (`assets/original`), PNG reader/writer |
| `modpack.c`, `modpack_data.c` | the example pack `assets/mod`, made from the dump + the pixel differences kept in the program (generated data by `tools/make_modpack.py`, Python with Pillow, run by hand) |
| `ico.png` | Windows executable/window icon; the Windows build turns it into a multi-size `.ico` resource |
| `emu.c` | emulation thread (50 VBL/s clock, saves, weapon helpers, audio of every VBL, hooks into the game code) |
| `main.c` | start-up, the window loop (one image per monitor refresh) and shutdown |
| `startup.c` | the screens before the game, drawn in its window with `ui2d`: the loading screen (files found, progress bar, two seconds or a fire button) and the one that explains that the game data is missing and waits for it |
| `app.h`, `app.c` | the state shared by the window-thread code (objects, display, options, folders) and the loading / saving of `options.json` |
| `game_input.c`, `fastinput.c` | keyboard, gamepads and menu navigation of every frame; the optional thread that reads the inputs 1000 times per second |
| `menu_ui.c`, `menu_options.c`, `musicpacks.c` | opening / closing the menu and redefining controls; what the menu contains and what each option does; the music packs found in `music/` |
| `devtest.c` | scripted input for the automatic tests (only with `DOW_TEST=1`) |

**The portable layer (`port/`).** `port.c` / `port.h` wrap the few OS services the host needs besides the window (threads, mutexes, the fatal-error dialog); `ui2d.c` / `ui2d.h` are a small
anti-aliased 2-D library (polygons by scanline, rounded rectangles, discs, strokes) with text rendered by `stb_truetype` from the two embedded Noto Sans faces (`ui2d_fonts.c`, generated from
the `.ttf` files in `thirdparty/fonts/` by `make_fonts.py`). The menu and the pad picture draw with it, so they do not depend on GDI and render identically on any OS; the fonts use the same
cell-height convention as the GDI code they replaced (`CreateFontA(-height)`), so the layout did not change.

**How the host is written.** The files of `host/` are formatted with `clang-format` (`host/.clang-format`; run `clang-format -i *.c *.h` in that folder): 120 columns, one statement per line,
every function with a comment that says what it is for, comments in English, and the sections of a file marked with `/* ---- title ---- */`. `app.h` describes how the window-thread code is divided and
what is shared. The data the program shares between modules has descriptive names (`master_volume`, `audio_out`, `lead_with_interp`...). The drawing of the pad picture is separated from its layout
(`padmap.c` / `padmap_backend.h`) so that a port to another system only has to write a new backend.

**Start-up** (`boot.c`): the original loader (`RUNME.TOS` unpacks and runs HAGA, which probes the machine, shows a menu, reads game data, patches the game and jumps into it)
always leaves the same memory on this machine, and `boot_state_make` builds it: the game's block (60000 bytes from logical offset `$5141C`) at `$2C00` and `$81000`,
the few variables that the loader's code (the hook at `$2000`, the HAGA library at `$3F8000`) still holds and the translated code reads (`LOADER_DATA`, TOS 2.06, 4 MB), and the CPU at the game's entry.
No 68000 code is executed from any file (the loader's routines are translated like the game's), so `RUNME.TOS` and `HAGA` are not needed; the selected original source only provides data.
It was checked against the real loader by playing the intro, the shop and the 12 missions (the graphics dump comes out identical). If the game ever jumps to an address that is not game code the host logs it and goes back to an earlier snapshot.

**Graphics dump** (`dump.c`): when `assets/original/index.json` does not exist the program plays the game by itself (intro → title → map → shop → each of the 12 missions
with scripted joystick and key input, with the immunity patch for the panels), decodes the graphics tables the game leaves in RAM and writes the PNG sheets, the
`*.idx.png` layers and `index.json` (format 2) of the release README. The content hashes in `index.json` are the ones `gfxpack.c` uses to recognise each graphic, so the
layout must not change; its sheets are identical, cell by cell, to the ones the original tool-chain wrote.

## Verification

The translation was checked instruction by instruction and VBL by VBL against Unicorn, an independent 68000 emulator: the 12 missions, the whole 4 MB of RAM, the YM registers and the palette.

---

# Dogs of War – código fuente nativo en C para Windows y Linux (`source/`)

Este es el programa completo del port para Windows/Linux de *Dogs of War* (Atari ST, versión HAGA de Pera Putnik): el código 68000 del propio juego traducido a **C**
(una función C por rutina del juego, con la instrucción original en un comentario, registros, variables y registros de hardware con nombre, y estructuras `if` / `else` /
`do … while` en lugar de saltos), más hosts nativos para Windows y Linux. Windows usa OpenGL y audio/entrada nativos; Linux usa SDL2.

> El juego es abandonware. `generated/` es la traducción del programa del juego a C, y el ejecutable la contiene.

## Estructura

```
source/
  build.bat, build.ps1   compilación de Windows (Zig, MinGW-w64 gcc o clang)
  build-linux.sh         compilación Linux x86-64 (GCC/Clang, pkg-config, SDL2)
  build-mac.sh           compilación macOS Apple Silicon (clang, SDL2.framework); package-mac.sh crea DogsOfWar.app
  mac/README-macOS.txt   cómo abrir la app de Mac y dónde van los ficheros del juego (va en el ZIP de Mac)
  generated/             el juego: game_XXXX.c (una función C por rutina), game.h, globals.h, dispatch.c
  runtime/               la «máquina» que rodea al código del juego
    cpu.h                registros, flags, macros (CALL, RTS, SETW, FL_*, COND, HOOK, IDLE_*...)
    machine.c            memoria, E/S del STE (vídeo, MFP, YM2149, teclado), interrupciones, cambio de contexto (fibras)
  host/                  el host común del juego y el backend de Windows
  port/                  capa de portabilidad POSIX/Windows, backends Linux SDL2 y biblioteca 2-D portable (ui2d)
                         que dibuja los menús (rasterizador + stb_truetype + Noto Sans incrustada)
  thirdparty/            código abierto incluido en el árbol y sus licencias: minimp3, stb_vorbis, stb_truetype, Noto Sans
                         (véase thirdparty/THIRD_PARTY.md)
```

## Compilación

### Windows

1. Instala un compilador de C y ponlo en el `PATH`: [Zig](https://ziglang.org/download/) (`zig cc`), MinGW-w64 (`gcc`) o LLVM `clang`. Para usar otro define `CC`
   (por ejemplo `set CC=C:\tools\zig\zig.exe cc`).
2. Ejecuta `build.bat` (incremental y en paralelo). Escribe `..\build\dowport.exe`; `build.bat -Out alguna\carpeta` compila en otro sitio, `-Clean` reconstruye todo.

### Linux x86-64

En Debian/Ubuntu instala `build-essential pkg-config libsdl2-dev` y ejecuta `bash build-linux.sh`. Por defecto, genera
`../build/dowport`, junto a las carpetas de datos y recursos. Usa `CC=clang` o `OUT=/ruta/de/salida` para elegir
compilador o carpeta de salida. SDL2 proporciona ventana, teclado/mandos y audio; el vídeo Linux se renderiza por
OpenGL 3.3 y admite los mismos shaders CRT y externos que Windows. SDL elige automáticamente un backend de audio
disponible; en escritorios Linux suele usar el servicio compatible con PulseAudio (también mediante PipeWire) y,
si no está, puede usar otro backend como ALSA. Define `SDL_AUDIODRIVER` solo para anular esa selección.

### macOS (Apple Silicon)

Con las herramientas de línea de comandos de Xcode y el `SDL2.framework` oficial (de `SDL2-2.32.x.dmg` de libsdl.org) en
`../mac-deps/` (o `SDL2_FW`), ejecuta `bash build-mac.sh` (escribe `../build-mac/dowport`) y después `bash package-mac.sh`,
que crea `DogsOfWar.app` (con SDL2 dentro, firma local) y `../dist/Dogs-of-War-Atari-ST-Recomp-for-macOS-arm64.zip` con
ella y los ficheros de apoyo de `../build/`. Las versiones publicadas las compila `../.github/workflows/mac.yml`. macOS solo
tiene el perfil «core» de OpenGL: `port/video_sdl.c` lo pide y adapta los shaders externos al cargarlos. Todo lo que es
solo para Mac está entre `#ifdef __APPLE__`, así que los programas de Windows y Linux no cambian. Aún sin probar en un
Mac real.

### RecompLauncher

`../recomplauncher.json` va en la raíz de cada paquete. El launcher arranca el programa con `--game=<fichero>` (el
fichero `DOW` o la imagen `.st`; cualquier otro termina con el código de salida 3) y `--amiga=<fichero>`, y define
`RECOMPLAUNCHER_DATA`, donde van entonces las opciones, partidas, `error.log` y el volcado de gráficos. Sin ellos no cambia nada.

## Ejecución

Para el ejecutable de Windows y una compilación Linux independiente, coloca uno de estos ficheros de datos directamente
en la carpeta **`original`** junto al ejecutable (`dowport.exe` en Windows, `dowport` en Linux). La AppImage de Linux
puede leer cualquiera de los ficheros admitidos desde `$XDG_DATA_HOME/dogs-of-war/original/` (normalmente
`~/.local/share/dogs-of-war/original/`) o usar por defecto su `original/DOW` incluido; define `DOW_ORIGINAL_DIR`
para usar otra carpeta.

- Datos de disco duro: el fichero debe llamarse `DOW` (sin extensión); CRC32 de referencia `6703B50F`. Es la conversión a disco duro de Pera Putnik, en la carpeta `FILES` de su versión de disco duro.
- Imagen de disco Replicants: `Dogs of War (1989)(Elite)[cr Replicants][t].st`; CRC32 `F6E84D7A` (829.440 bytes). Colócala directamente en `original/`. Se detecta por CRC, así que también sirve otro nombre `.st` con el mismo CRC.

Si están las dos, se usa `original/DOW`. La imagen se lee directamente; no se crea un `DOW` alternativo. El primer arranque prepara por sí solo,
en unos segundos, `assets/original/` (el volcado de gráficos, véase más abajo). Todo lo demás (opciones, partidas guardadas, música,
shaders, packs gráficos) está descrito en el README de la versión publicada.

Variables de entorno para desarrollo (solo con `DOW_TEST=1`, no se guarda nada en `options.json`): `DOW_STATE=fichero.dows` arranca desde una instantánea, `DOW_SECONDS`, `DOW_SHOTS=dir` +
`DOW_SHOT_EVERY`, `DOW_KEYS="t:scancode,..."`, `DOW_JOYSEQ="t:bits,..."`, `DOW_MSEQ="t:open|close|up|down|left|right|enter,..."`, `DOW_NOINPUT`, `DOW_GRAFICO=pack`,
`DOW_SONIDO=0`, `DOW_AIM=<bits J_*>` (+ `DOW_AIM_FROM`, `DOW_AIM_TO`: stick derecho pulsado por guion), `DOW_AUTOMISSION=<valor de la misión>` (entra en esa misión desde el mapa y reproduce un guion de doble stick; usar con `DOW_PLAYERLOG=1`), `DOW_MASKH=<altura>` (simula que la imagen tiene esa altura: comprueba la máscara de fósforo independiente de la resolución). Volcado de gráficos: `DOW_NODUMP=1` (no hacerlo al arrancar), `DOW_DUMP_OUT=dir` (hacerlo allí y salir), `DOW_DUMP_SHOTS=dir` (capturas de la partida guionizada), `DOW_DUMP_MISSIONS=n`.

## Cómo leer el código generado

```c
/* 0091E0  wait_two_vbl */
void wait_two_vbl(void)
{
    if (resume_pc) goto resume_dispatch;                 /* loaded state / dynamic jump: see the end of the routine */
    do {
        BUDGET_CHECK(0x91E0U);
        /* 0091E0  tst.w  $26e(a5) */
        /* 0091E4  beq  $91ec */
        IDLE_EVERY(0x91E0U);
        if (rd16(V_026E) != 0) {
            wr16(HW_PALETTE, 0);                             /* 0091E6  move.w  #$0,$ff8240.l */
        } else {
            SETW(d1, d1 | (d0 & 0xFFFF));                    /* 0091EC  or.w  d0,d1 */
        }
        /* 0091EE  tst.w  $1df2(a5) */
        /* 0091F2  bpl  $91e0 */
    } while ((int16_t)rd16(V_1DF2) >= 0);
    ...
```

* **Una función C = una rutina del juego.** `bsr`/`jsr` son llamadas C (`CALL(nombre, dirección_de_retorno)`) y `rts` es `RTS()` (`return`). La dirección de retorno también se
  apila en la pila emulada, porque el juego lee y escribe esa pila y la RAM debe acabar idéntica a la del Atari.
* **Registros**: `d0..d7`, `a0..a6`, `a7` (pila) son variables globales de 32 bits. Un `move.w` solo cambia la parte baja: `SETW(d0, valor)`; `SETB` para bytes.
  Los flags son `fx fn fz fv fc` y solo se calculan donde alguien los lee después; la mayoría de las comparaciones se funden con su salto: `cmp.w #$fffc,$a(a0)` + `beq` es
  `if (rd16(a0 + 0xA) == 0xFFFC)`.
* **Memoria**: `rd8/rd16/rd32(dir)` y `wr8/wr16/wr32(dir, valor)` (big-endian, como el 68000). `V_xxxx` son variables globales de la RAM baja (el juego usa `a5`
  como base y siempre vale 0: `d(a5)` es simplemente la dirección `d`), `HW_xxxx` son registros de hardware (paleta, YM2149, MFP, teclado).
* **Comentarios**: la instrucción original (`/* 00B0C6  tst.w  $26(a6) */`) acompaña a cada línea de C; las que se funden llevan los dos comentarios.
* **Saltos**: lo que se pudo estructurar son `if`/`else`/`do…while`/`for(;;)`; el resto son `goto L_xxxxxx`. Las etiquetas que solo se usan para reanudar quedan
  al final de la rutina, en `resume_dispatch:` (permite cargar un estado guardado en mitad de una llamada, y los saltos calculados).
* **Ceder el control** (`BUDGET_CHECK`, `HOOK`, `IDLE_*`, `SOFT`): puntos donde el juego devuelve el control al anfitrión —por ejemplo la espera del VBL—; están en `runtime/cpu.h`.
  El juego se ejecuta en una fibra de Windows o una corrutina `ucontext` de Linux (`machine.c`), así que cada rutina es una función C normal con su pila de llamadas.
* **Retornos no locales**: algunas rutinas vuelven «más arriba» de lo normal (descartan su dirección de retorno y hacen `rts`). Cada `CALL` comprueba que la dirección desapilada
  sea la esperada y, si no lo es, la rutina que llama también termina (`CHECK_NONLOCAL`).
* **Parches**: `g_cpu.patch[0]` (inmunidad: `player_start_death` vuelve de inmediato) y `g_cpu.patch[1]` (corrección del script de enemigos) son alternativas de una instrucción.
* **Edítalo con libertad**: los ficheros de `generated/` son el código fuente de ahora en adelante. Para dar nombre a una rutina o a una variable, renómbrala ahí
  (y en `game.h` / `globals.h`).

## Anfitrión (`host/`)

| fichero | función |
|---|---|
| `tos.c`, `hooks.c`, `state.c`, `boot.c` | mini-TOS (GEMDOS/BIOS/XBIOS), planificador del VBL (zonas de paleta del timer B, música del timer C, muestras del timer A, teclado), ganchos del anfitrión, instantáneas de la máquina (`.dows`), estado de arranque (`boot.c`: lo que el cargador original deja en memoria, construido a partir de los ficheros del juego) |
| `scene.c`, `sprites.c`, `level.c` | captura de escena (unidades → sprites decodificados de las tablas del juego y validados con lo que el juego dibuja), mapas verticales de los niveles para los packs gráficos |
| `render.c`, `present.c` | composición de fotogramas a la frecuencia del monitor (interpolación, filtros de enemigos, corrección del scroll) |
| `ym.c`, `mixer.c`, `mp3.c`, `audioout.c` | YM2149, mezclador de muestras de 4 bits (multicanal + panorámica estéreo), decodificación de música con los decodificadores abiertos de `../thirdparty/` (MP3 vía minimp3, OGG vía stb_vorbis, WAV con un lector propio; bancos de música), waveOut/WASAPI en Windows o audio SDL2 en Linux |
| `lang.c` | ficheros de idioma (`data/languages/*.xml`) y `tr(id)`, usados por todos los textos de los menús |
| `video.c`, `../port/video_sdl.c`, `menu.c`, `input.c`, `cfg.c` | ventana OpenGL en Windows o SDL2 por software en Linux, menú de opciones con `../port/ui2d.c`, teclado/mandos con teclas y botones redefinibles y apuntado con doble stick, `options.json` |
| `../amiga/amiga_music.c`, `amiga_disk.c`, `dwam_*.c` | la música del disco Amiga del propio jugador: `amiga_disk.c` encuentra el controlador de sonido en un `.adf` o en un `.lha` de WHDLoad (con un pequeño decodificador LH5, reconocido por CRC32); `dwam_*.c` es ese controlador traducido del 68000 a C (generado como el código del Atari, con un `cpu.h` privado y una memoria Amiga propia); `amiga_music.c` emula las cuatro voces de Paula y avanza el controlador al ritmo de la CIA |
| `padmap.c`, `padmap_backend.h`, `padmap_ui2d.c` | la imagen del mando de la pestaña Controles: núcleo portable (disposición y textos) + backend de dibujo (ui2d a 3x, así que se dibuja igual en cualquier sistema; otro sistema escribe su propio `padmap_<backend>.c`) |
| `gfxpack.c`, `dump.c`, `png.c` | packs gráficos, el volcado de gráficos (`assets/original`), lector/escritor de PNG |
| `modpack.c`, `modpack_data.c` | el pack de ejemplo `assets/mod`, hecho a partir del volcado y de las diferencias de píxeles que lleva el programa (datos generados con `tools/make_modpack.py`, Python con Pillow, a mano) |
| `ico.png` | icono del ejecutable y de la ventana en Windows; el script de Windows lo convierte en un recurso `.ico` |
| `emu.c` | hilo de emulación (reloj de 50 VBL/s, guardados, ayudas de armas, audio de cada VBL, ganchos en el código del juego) |
| `main.c` | arranque, el bucle de la ventana (una imagen por refresco del monitor) y el cierre |
| `startup.c` | las pantallas previas al juego, dibujadas en su ventana con `ui2d`: la de carga (ficheros encontrados, barra de progreso, dos segundos o un botón de disparo) y la que explica que faltan los datos del juego y los espera |
| `app.h`, `app.c` | el estado compartido por el código del hilo de la ventana (objetos, pantalla, opciones, carpetas) y la carga / el guardado de `options.json` |
| `game_input.c`, `fastinput.c` | teclado, mandos y navegación del menú en cada fotograma; el hilo opcional que lee las entradas 1000 veces por segundo |
| `menu_ui.c`, `menu_options.c`, `musicpacks.c` | abrir / cerrar el menú y redefinir controles; qué contiene el menú y qué hace cada opción; los packs de música que hay en `music/` |
| `devtest.c` | entrada guionizada para las pruebas automáticas (solo con `DOW_TEST=1`) |

**La capa portable (`port/`).** `port.c` / `port.h` envuelven los pocos servicios del sistema que el anfitrión necesita además de la ventana (hilos, mutexes, el diálogo de error fatal);
`ui2d.c` / `ui2d.h` son una pequeña biblioteca 2-D con antialiasing (polígonos por scanlines, rectángulos redondeados, discos, trazos) con texto renderizado por `stb_truetype` desde las dos
fuentes Noto Sans incrustadas (`ui2d_fonts.c`, generado a partir de los `.ttf` de `thirdparty/fonts/` por `make_fonts.py`). El menú y la imagen del mando dibujan con ella, así que no dependen
de GDI y se ven igual en cualquier sistema; las fuentes usan la misma convención de altura de celda que el código GDI que sustituyeron (`CreateFontA(-altura)`), de modo que la disposición no cambió.

**Cómo está escrito el anfitrión.** Los ficheros de `host/` están formateados con `clang-format` (`host/.clang-format`; ejecuta `clang-format -i *.c *.h` en esa carpeta): 120 columnas, una sentencia por línea,
cada función con un comentario que dice para qué sirve, comentarios en inglés y las secciones de un fichero marcadas con `/* ---- título ---- */`. `app.h` describe cómo se reparte el código del hilo de la
ventana y qué se comparte. Los datos que el programa comparte entre módulos tienen nombres descriptivos (`master_volume`, `audio_out`, `lead_with_interp`...). El dibujo de la imagen del mando está separado de su
disposición (`padmap.c` / `padmap_backend.h`) para que un port a otro sistema solo tenga que escribir un backend nuevo.

**Arranque** (`boot.c`): el cargador original (`RUNME.TOS` descomprime y ejecuta HAGA, que sondea la máquina, muestra un menú, lee los datos del juego, lo parchea y salta a él)
deja siempre la misma memoria en esta máquina, y `boot_state_make` la construye: el bloque del juego (60000 bytes desde el desplazamiento lógico `$5141C`) en `$2C00` y `$81000`,
las pocas variables que conserva el código del cargador (el gancho de `$2000`, la biblioteca HAGA de `$3F8000`) y que lee el código traducido (`LOADER_DATA`, TOS 2.06, 4 MB), y la CPU en el punto de entrada del juego.
No se ejecuta código 68000 de ningún fichero (las rutinas del cargador están traducidas igual que las del juego), así que `RUNME.TOS` y `HAGA` no hacen falta; la fuente original seleccionada solo aporta datos.
Se comprobó contra el cargador real jugando la intro, la tienda y las 12 misiones (el volcado de gráficos sale idéntico). Si alguna vez el juego salta a una dirección que no es código del juego, el anfitrión lo registra y vuelve a una instantánea anterior.

**Volcado de gráficos** (`dump.c`): cuando no existe `assets/original/index.json` el programa juega al juego por sí mismo (intro → título → mapa → tienda → cada una de las 12 misiones
con entrada guionizada de joystick y teclado, con el parche de inmunidad para los paneles), decodifica las tablas de gráficos que el juego deja en la RAM y escribe las hojas PNG, las
capas `*.idx.png` y el `index.json` (formato 2) del README de la versión publicada. Los hashes de contenido de `index.json` son los que usa `gfxpack.c` para reconocer cada gráfico, así que la
disposición no debe cambiar; sus hojas son idénticas, celda por celda, a las que escribía la cadena de herramientas original.

## Verificación

La traducción se comprobó instrucción por instrucción y VBL por VBL contra Unicorn, un emulador 68000 independiente: las 12 misiones, los 4 MB de RAM completos, los registros del YM y la paleta.
