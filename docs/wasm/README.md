# Railway Reservation: C running in the browser (WebAssembly)

The booking rules of the railway system are written in **C** (`railway_core.c`),
compiled to **WebAssembly** (`railway.wasm`), and called by a web page
(`index.html`). The page only shows screens. The decisions (unique PNR, seat
count, reject a full train, 75% refund, input checks) are made by C functions.

## Try it
Double-click `index.html`. It works by itself, with no server and no internet.

## What is in this folder

| File | What it is |
|---|---|
| `railway_core.c` | The rules, as plain C functions. **This is the C part.** |
| `railway_core.h` | The list of functions, error codes and constants |
| `railway.wasm` | `railway_core.c` compiled to WebAssembly (6 KB) |
| `index.html` | The finished page, with `railway.wasm` inside it |
| `index.template.html` | The page source (screens and JavaScript, no C inside) |
| `test_core.c` | 46 checks for the C rules, run in a normal terminal |
| `build.sh`, `build_page.py` | Rebuild the `.wasm` and `index.html` after a change |

## Check the C rules in the terminal (works on a Mac)
```
gcc -Wall -Wextra -o test_core test_core.c railway_core.c
./test_core
```
Last line should say `46 passed, 0 failed`.

## How the page talks to C
1. The page loads `railway.wasm` and gets the C functions, for example `rw_book()`.
2. Text (name, date) is written into a small buffer that C owns, then the function is called.
3. C returns a number: a PNR, a refund, or a negative error code (`RW_E_FULL` = -2).
4. The page turns that number into a message. Each message says which C function decided it.

## How this differs from the terminal program in `src/`
It follows the **same rules**, but it is **not the same files**. The terminal
program mixes the rules with `printf` and `scanf`, and saves with `fopen`.
A browser has neither, so the rules were rewritten as functions that take values
and return results. That also makes them easy to test (`test_core.c`).

| | Terminal program (`src/`) | This version |
|---|---|---|
| Rules (PNR, seats, full train, refund) | C | C (rewritten as pure functions) |
| Screens | text menu | web page |
| Saving | `fopen` / `fwrite` to `data/*.dat` | browser storage (JSON), put back into C at start |
| Money | float | whole paise (Rs 1500.00 = 150000) |
| Waiting list | optional | not included |

Say this plainly if anyone asks: the web page runs a C version of the rules,
not the terminal program itself.

## Put it in your GitHub repo
Copy this whole folder into `docs/`, so the page is `docs/wasm/index.html`.
With GitHub Pages set to the `docs` folder, the address is
`https://<your-username>.github.io/<repo-name>/wasm/`

```
git add docs/wasm
git commit -m "Add C + WebAssembly version"
git push
```

## Rebuild after changing the C code
`railway.wasm` and `index.html` are already built, so you only need this if you
edit `railway_core.c`. Apple's own `clang` cannot build WebAssembly, so install
a full one first:
```
brew install llvm lld
./build.sh
```
(Alternative: Emscripten. `brew install emscripten`, then
`emcc railway_core.c -O2 -s STANDALONE_WASM -Wl,--no-entry -o railway.wasm`
and `python3 build_page.py`. The function names are exported by
`railway_core.h`, so add `-s EXPORT_ALL=1` if emcc does not export them.)

## What was tested
- `test_core.c`: 46 checks of the C rules, native.
- The same C file compiled to WebAssembly and called from Node.
- The finished `index.html` opened from a file in Chromium: 31 checks through the
  screens (booking, full train, wrong input, cancel and refund, seat reuse,
  status, admin, reload keeps the data, no HTML injection, no console errors).
- Not tested on a Mac or in Safari. `build.sh` was run only on Linux.
