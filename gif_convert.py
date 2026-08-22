import sys
import io
import argparse
from pathlib import Path

try:
    from PIL import Image
except ImportError:
    print("ERROR: pip install Pillow")
    sys.exit(1)

def convert(input_path: str, max_size: int, colors: int, skip: int):
    input_path = Path(input_path)

    if not input_path.exists():
        print(f"ERROR: File not found → {input_path}")
        sys.exit(1)

    if input_path.suffix.lower() != '.gif':
        print(f"ERROR: .gif file দাও। Got: {input_path.suffix}")
        sys.exit(1)

    var_name  = input_path.stem.lower().replace('-','_').replace(' ','_').replace('.','_')
    output_h  = input_path.parent / f"{var_name}.h"

    img      = Image.open(input_path)
    n_frames = getattr(img, 'n_frames', 1)
    orig_w, orig_h = img.size

    ratio = min(max_size / orig_w, max_size / orig_h)
    new_w = max(1, int(orig_w * ratio))
    new_h = max(1, int(orig_h * ratio))

    print(f"Converting: {input_path.name} → {new_w}x{new_h}, colors={colors}, skip={skip}")

    frames, durations = [], []
    canvas = Image.new("RGBA", img.size, (0, 0, 0, 255))

    for i in range(n_frames):
        img.seek(i)
        dur   = img.info.get('duration', 80)
        frame = img.copy().convert("RGBA")
        if img.info.get('disposal', 0) == 2:
            canvas = Image.new("RGBA", img.size, (0, 0, 0, 255))
        canvas.paste(frame, (0, 0), frame)
        if i % skip != 0:
            continue
        resized = canvas.copy().resize((new_w, new_h), Image.LANCZOS)
        frames.append(resized.convert('P', palette=Image.ADAPTIVE, colors=colors))
        durations.append(dur * skip)
        print(f"  Frame {len(frames)}/{n_frames//skip+1}", end='\r')

    print()

    buf = io.BytesIO()
    if len(frames) == 1:
        frames[0].save(buf, format='GIF')
    else:
        frames[0].save(buf, format='GIF', save_all=True,
            append_images=frames[1:], duration=durations, loop=0, optimize=True)

    gif_bytes = buf.getvalue()
    size_kb   = len(gif_bytes) / 1024
    print(f"  Size: {size_kb:.1f} KB | Frames: {len(frames)}")

    with open(output_h, 'w') as f:
        f.write(f"#pragma once\n#include <pgmspace.h>\n\n")
        f.write(f"const uint8_t {var_name}_data[] PROGMEM = {{\n")
        for i, byte in enumerate(gif_bytes):
            if i % 16 == 0: f.write("    ")
            f.write(f"0x{byte:02X}")
            if i < len(gif_bytes) - 1: f.write(", ")
            if (i + 1) % 16 == 0: f.write("\n")
        if len(gif_bytes) % 16 != 0: f.write("\n")
        f.write("};\n")

    print(f"\n✅ Done! → {output_h.name}")
    print(f"   #include \"{output_h.name}\"")
    print(f"   {{ {var_name}_data, sizeof({var_name}_data), \"{var_name}\" }},")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="GIF → ESP32 PROGMEM Header")
    parser.add_argument("gif_file")
    parser.add_argument("--size",   type=int, default=128, choices=range(32,161), metavar="[32-160]")
    parser.add_argument("--colors", type=int, default=128, choices=[32,64,96,128,192,256])
    parser.add_argument("--skip",   type=int, default=1)
    args = parser.parse_args()
    convert(args.gif_file, args.size, args.colors, args.skip)
    
