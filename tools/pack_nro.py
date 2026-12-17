#!/usr/bin/env python3
"""Local version of web/index.html: put the game's own icon into the CI-built NRO.

    py tools/pack_nro.py <base.nro> <LVNS3.EXE> <out.nro>

Needs Pillow. The output carries the original icon, so never commit it.
"""
import io
import struct
import sys

from PIL import Image


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def icon_dib(exe):
    """The largest RT_ICON image in the PE resource section."""
    pe = u32(exe, 0x3C)
    if exe[:2] != b"MZ" or exe[pe:pe + 4] != b"PE\0\0":
        raise SystemExit("not a Windows executable")
    sections = pe + 24 + u16(exe, pe + 20)
    for i in range(u16(exe, pe + 6)):
        o = sections + i * 40
        if exe[o:o + 8] == b".rsrc\0\0\0":
            rva, raw = u32(exe, o + 12), u32(exe, o + 20)
            break
    else:
        raise SystemExit("no .rsrc section")

    icons = []

    def walk(off, level):
        count = u16(exe, raw + off + 12) + u16(exe, raw + off + 14)
        for i in range(count):
            entry = raw + off + 16 + i * 8
            ident, sub = u32(exe, entry), u32(exe, entry + 4)
            val = sub & 0x7FFFFFFF
            if level < 2:
                if sub & 0x80000000 and (level or ident == 3):  # 3 = RT_ICON
                    walk(val, level + 1)
            else:
                data_rva, size = u32(exe, raw + val), u32(exe, raw + val + 4)
                start = raw + data_rva - rva
                icons.append(exe[start:start + size])

    walk(0, 0)
    if not icons:
        raise SystemExit("no icon in the executable")
    return max(icons, key=lambda d: u32(d, 4) * u16(d, 14))


def icon_jpeg(dib):
    """256x256 JPEG, transparent pixels on white, nearest-neighbour scaled."""
    header, width = u32(dib, 0), u32(dib, 4)
    height = abs(struct.unpack_from("<i", dib, 8)[0]) // 2
    bpp = u16(dib, 14)
    if bpp not in (4, 8, 24, 32):
        raise SystemExit("unsupported icon depth %d" % bpp)
    colors = u32(dib, 32) or (1 << bpp if bpp <= 8 else 0)
    xor = header + (colors * 4 if bpp <= 8 else 0)
    xor_row = (width * bpp + 31) // 32 * 4
    mask = xor + xor_row * height
    mask_row = (width + 31) // 32 * 4

    img = Image.new("RGB", (width, height), "white")
    for y in range(height):
        row = xor + (height - 1 - y) * xor_row
        mrow = mask + (height - 1 - y) * mask_row
        for x in range(width):
            alpha = 255
            if bpp <= 8:
                if bpp == 8:
                    idx = dib[row + x]
                else:
                    idx = dib[row + (x >> 1)] & 15 if x & 1 else dib[row + (x >> 1)] >> 4
                b, g, r = dib[header + idx * 4:header + idx * 4 + 3]
            elif bpp == 24:
                b, g, r = dib[row + x * 3:row + x * 3 + 3]
            else:
                b, g, r, alpha = dib[row + x * 4:row + x * 4 + 4]
            if bpp != 32 and dib[mrow + (x >> 3)] & (0x80 >> (x & 7)):
                continue
            a = alpha / 255
            img.putpixel((x, y), tuple(round(c * a + 255 * (1 - a)) for c in (r, g, b)))

    out = io.BytesIO()
    img.resize((256, 256), Image.NEAREST).save(out, "JPEG", quality=95, subsampling=2)
    return out.getvalue()


def patch_icon(nro, jpeg):
    """Rewrite the ASET block after the NRO image with a new icon."""
    size = u32(nro, 0x18)
    if nro[0x10:0x14] != b"NRO0" or nro[size:size + 4] != b"ASET":
        raise SystemExit("not an NRO with an asset section")
    aset = nro[size:]
    _, _, nacp_off, nacp_size, rom_off, rom_size = struct.unpack_from("<6Q", aset, 8)
    nacp = aset[nacp_off:nacp_off + nacp_size]
    romfs = aset[rom_off:rom_off + rom_size]
    nacp_at = 56 + len(jpeg) if nacp_size else 0
    rom_at = 56 + len(jpeg) + len(nacp) if rom_size else 0
    head = aset[:8] + struct.pack("<6Q", 56, len(jpeg), nacp_at, len(nacp), rom_at, len(romfs))
    return nro[:size] + head + jpeg + nacp + romfs


def main():
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    base, exe, out = sys.argv[1:]
    with open(base, "rb") as f:
        nro = f.read()
    with open(exe, "rb") as f:
        jpeg = icon_jpeg(icon_dib(f.read()))
    result = patch_icon(nro, jpeg)
    with open(out, "wb") as f:
        f.write(result)
    print("wrote %s (%d bytes, icon %d bytes)" % (out, len(result), len(jpeg)))


if __name__ == "__main__":
    main()
