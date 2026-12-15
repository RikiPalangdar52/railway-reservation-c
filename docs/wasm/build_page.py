#!/usr/bin/env python3
"""Puts railway.wasm inside index.template.html and writes index.html.
The result is ONE file that works by double-clicking it (no server needed)."""
import base64, pathlib

here = pathlib.Path(__file__).resolve().parent
wasm = (here / "railway.wasm").read_bytes()
template = (here / "index.template.html").read_text(encoding="utf-8")
if "__WASM_B64__" not in template:
    raise SystemExit("index.template.html has no __WASM_B64__ placeholder")
page = template.replace("__WASM_B64__", base64.b64encode(wasm).decode("ascii"))
(here / "index.html").write_text(page, encoding="utf-8")
print("index.html written (%d bytes of C code inside)" % len(wasm))
