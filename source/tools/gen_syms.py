#!/usr/bin/env python3
"""Writes config/ge.syms.toml (for N64Recomp) from what the ROM itself gives:
spimdisasm's function lists and n64sym's libultra names."""
import csv
from pathlib import Path
HERE = Path(__file__).resolve().parent
SECTIONS = [  # name, rom, vram, end
    ('boot', 0x1000, 0x70000400, 0x70020D90),
    ('game', 0x34B30, 0x7F000000, 0x7F0E2D50),
]
LIB_START = 0x7000CF90
names = {}
WRONG = {'MusPtrBankGetCurrent', 'MusFxBankNumberOfEffects', '__rmonPanic'}
for line in (HERE / 'n64sym.txt').read_text().splitlines():
    a, n = line.split(); a = int(a, 16)
    if a >= LIB_START and '_text_' not in n and n not in WRONG:
        names[a] = n
names.update(eval((HERE / 'names.txt').read_text()))
# The cosine (adds a quarter turn) has no return: it runs on into the sine. Its
# code is given twice, so the converted cosine holds the sine's body too.
RUNS_ON = {0x7F057EA0}
SPLITS = eval((HERE / 'splits.txt').read_text())
out, used, starts = [], set(), set()
for sec, rom, vram, end in SECTIONS:
    cuts = {int(r['address'], 16) for r in csv.DictReader(open(HERE / f"{'lo' if sec == 'boot' else 'hi'}_funcs.csv"))}
    cuts = sorted({a for a in cuts | set(SPLITS['add']) if vram <= a < end} - set(SPLITS['join']))
    out.append(f'[[section]]\nname = ".{sec}"\nrom = 0x{rom:X}\nvram = 0x{vram:X}\nsize = 0x{end - vram:X}\n\nfunctions = [')
    ends = dict(zip(cuts, cuts[1:] + [end]))
    for a in cuts:
        b = ends[ends[a]] if a in RUNS_ON else ends[a]
        n = names.get(a, f'func_{a:08X}')
        if n in used: n = f'{n}_{a:08X}'
        used.add(n); starts.add(a)
        out.append(f'    {{ name = "{n}", vram = 0x{a:08X}, size = 0x{b - a:X} }},')
    out.append(']\n')
(HERE.parent / 'config/ge.syms.toml').write_text('\n'.join(out))
print(len(starts), 'functions; names not at a start:', [f'{a:08X} {n}' for a, n in names.items() if a not in starts])
