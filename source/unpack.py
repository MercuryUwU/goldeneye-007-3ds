#!/usr/bin/env python3
"""Lays the ROM's code and unpacked start-up data out as one flat image (build/flat.bin)."""
import sys,zlib,struct
r=open('rom.z64','rb').read()
print(r[0x21990:0x219a0].hex())
assert r[0x21990:0x21992]==b'\x11\x72'
d=zlib.decompressobj(-15); data=d.decompress(r[0x21992:0x33590]); print('data',hex(len(data)),'packed end',hex(0x33590-len(d.unused_data)))
open('data.bin','wb').write(data)
open('ram_lo.bin','wb').write(b'\0'*0x400+r[0x1000:0x21990]+data)
import os
os.makedirs('build',exist_ok=True)
open('build/flat.z64','wb').write(r+data)      # the ROM with the unpacked data behind it at 0xC00000: what N64Recomp reads
