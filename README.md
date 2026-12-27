# ELIZA Chat (SDL3 & WebAssembly)

A C++17 ELIZA-style conversational chatbot built with **SDL3** for native Windows builds and **SDL3 + Emscripten** for WebAssembly in the browser.

## Project Structure

* `main.cpp`: ELIZA pattern-matching and pronoun reflection engine alongside the SDL3 window, text input, and rendering loop.

* `build.bat`: Windows MSYS2 UCRT64 build script that compiles `main.cpp` into `game\midnight_entry.exe`, copies required DLLs and image assets, and runs the executable.

* `build_web.bat`: Windows launcher that invokes `build_web.sh` inside MSYS2 UCRT64 to avoid path mismatches in the Emscripten cache.

* `build_web.sh`: Emscripten build script that sets up or builds the SDL3 port, compiles `main.cpp` to WebAssembly (`docs/index.html`), and starts a local server on `http://localhost:8080`.

* `shell.html`: Custom HTML template for the Emscripten build that hosts the `<canvas>`, loading/error status overlay, and keyboard focus handling.

## Prerequisites

* **Windows Native Build (`build.bat`)**: MSYS2 installed at `C:\msys64` with the `ucrt64` toolchain (`g++`, `ldd`), `SDL3`, and `SDL3_image`.

* **WebAssembly Build (`build_web.bat` / `build_web.sh`)**: MSYS2 UCRT64 with `mingw-w64-ucrt-x86_64-emscripten` and Python (`python` in `PATH`) for serving `docs/`.

## Building and Running

### Native Windows Build

Run `build.bat` from the project directory:

```bat
build.bat

```

This creates `game\midnight_entry.exe` (and `game\img\`), copies dependent DLLs from `C:\msys64\ucrt64\bin`, and launches the application.

### WebAssembly / Emscripten Build

Run `build_web.bat` (or `./build_web.sh` inside an MSYS2 UCRT64 shell):

```bat
build_web.bat

```

The script outputs `docs/index.html` (using `shell.html` if present), opens `http://localhost:8080/index.html`, and serves `docs/` on port `8080`.

## Build Notes

* `build_web.sh` uses `EM_CACHE="C:/emcache"`, defaults to `-O0` (skipping `wasm-opt`), and builds the `sdl3` port via `embuilder` unless `SDL_PREFIX` is set.

* If `img/` or loose image files (`png`, `jpg`, `jpeg`, `bmp`, `gif`, `webp`) are present, `build_web.sh` preloads them into `/img` in the virtual filesystem.

Would you like to include a **Usage / Controls** section (typing, Backspace, Enter, and `quit` behavior) in the `README.md` as well?

## Credits and license

C++/SDL3 port of [eliza.py](https://github.com/jezhiggins/eliza.py)
by Joe Strout, Jeff Epler and Jez Higgins, inspired by Joseph
Weizenbaum's ELIZA (1966). MIT licensed; see LICENSE.
