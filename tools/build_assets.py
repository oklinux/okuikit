#!/usr/bin/env python3
"""Pack AI-generated UI skin images into a single okuikit.okui atlas."""
import struct
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
RAW = ROOT / "assets" / "raw"
OUT = ROOT / "assets" / "okuikit.okui"
ATLAS_W, ATLAS_H = 1024, 512

# name -> (file, target_w, target_h, atlas_x, atlas_y, slice_l, slice_t, slice_r, slice_b,
#          pad_l, pad_t, pad_r, pad_b, flags)
ITEMS = [
    ("button.normal", "btn_normal.png", 256, 96, 0, 0, 32, 28, 32, 28, 18, 8, 18, 8, 1),
    ("button.hover", "btn_hover.png", 256, 96, 256, 0, 32, 28, 32, 28, 18, 8, 18, 8, 1),
    ("button.pressed", "btn_pressed.png", 256, 96, 512, 0, 32, 28, 32, 28, 18, 8, 18, 8, 1),
    ("entry.bg", "input.png", 320, 72, 0, 128, 24, 20, 24, 20, 16, 10, 16, 10, 1),
    ("panel.bg", "panel.png", 256, 192, 0, 224, 32, 32, 32, 32, 16, 16, 16, 16, 1),
]


def crop_alpha(im: Image.Image) -> Image.Image:
    alpha = im.getchannel("A")
    # 忽略 AI 生成图边缘的极低透明度噪点
    bbox = alpha.point(lambda v: 255 if v > 32 else 0).getbbox()
    return im.crop(bbox) if bbox else im


def main() -> None:
    atlas = Image.new("RGBA", (ATLAS_W, ATLAS_H), (0, 0, 0, 0))
    entries = []
    for (name, fname, w, h, ax, ay, sl, st, sr, sb, pl, pt, pr, pb, flags) in ITEMS:
        src = Image.open(RAW / fname).convert("RGBA")
        src = crop_alpha(src).resize((w, h), Image.Resampling.LANCZOS)
        atlas.alpha_composite(src, (ax, ay))
        entries.append((name, ax, ay, w, h, sl, st, sr, sb, pl, pt, pr, pb, flags))
        print(f"{name:16s} {w}x{h} @ {ax},{ay}")

    with open(OUT, "wb") as f:
        f.write(b"OKUI")
        f.write(struct.pack("<IIII", 1, ATLAS_W, ATLAS_H, len(entries)))
        for (name, x, y, w, h, sl, st, sr, sb, pl, pt, pr, pb, flags) in entries:
            nb = name.encode("utf-8")[:31].ljust(32, b"\0")
            f.write(nb)
            f.write(struct.pack("<IIIIiiiiiiiiI", x, y, w, h, sl, st, sr, sb, pl, pt, pr, pb, flags))
        f.write(atlas.tobytes())

    preview = Image.new("RGBA", (ATLAS_W, ATLAS_H), (70, 72, 80, 255))
    preview.alpha_composite(atlas)
    preview.save(ROOT / "assets" / "atlas_preview.png")
    print(f"wrote {OUT} ({OUT.stat().st_size} bytes)")


if __name__ == "__main__":
    main()