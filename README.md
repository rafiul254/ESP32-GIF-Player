# 🎬 ESP32 Fullscreen GIF Player

<div align="center">

![ESP32](https://img.shields.io/badge/ESP32-Dev%20Board-red?style=for-the-badge&logo=espressif&logoColor=white)
![PlatformIO](https://img.shields.io/badge/PlatformIO-IDE-orange?style=for-the-badge&logo=platformio&logoColor=white)
![Arduino](https://img.shields.io/badge/Framework-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)

**Animated GIF player on a 1.8" ST7735 TFT display using ESP32.**  
GIF data stored in ESP32 Flash (PROGMEM) — no SD card needed!  
Auto-cycles through 6 animations every 8 seconds.

</div>

---

## 📸 Demo

| Loki | Black Panther | Iron Man |
|:---:|:---:|:---:|
| ![Loki](https://media.giphy.com/media/angry-loki/giphy.gif) | ![BP](https://media.giphy.com/media/black-panther/giphy.gif) | ![IM](https://media.giphy.com/media/iron-man/giphy.gif) |

> **Animations:** Loki · Black Panther · Iron Man · Marvel · Demon Slayer · One Piece

---

## ✨ Features

- 🖥️ **Fullscreen 160×128** — GIF fills entire ST7735 display  
- 💾 **No SD Card** — GIF data stored directly in ESP32 Flash (PROGMEM)  
- 🔄 **Auto-cycle** — changes animation every 8 seconds automatically  
- ✨ **Smooth wipe transition** — between each GIF  
- 📺 **6 animations** — Marvel + Anime themed  
- 🛠️ **Easy to add more** — just run `gif_convert.py` on any GIF  

---

## 🔧 Hardware

### Components Required

| Component | Specification |
|-----------|--------------|
| ESP32 | Development Board (38-pin or 30-pin) |
| TFT Display | ST7735 1.8" 160×128 SPI |
| Jumper Wires | Male-to-Female |
| Breadboard | Optional |

---

### 📌 Pin Connections

```
ESP32                ST7735 Display
─────────────────────────────────────
GPIO 18  ──────────  CLK / SCL
GPIO 23  ──────────  SDA / MOSI
GPIO  5  ──────────  CS
GPIO  2  ──────────  RS / DC
GPIO  4  ──────────  RST
3.3V     ──────────  VCC
GND      ──────────  GND (any GND pin)
```

> ⚠️ **Use 3.3V only** — ST7735 is NOT 5V tolerant!

---

## 🛠️ Software Setup

### 1. Install VS Code + PlatformIO

- Download [VS Code](https://code.visualstudio.com/)
- Install **PlatformIO IDE** extension from VS Code marketplace

### 2. Clone or Download this Repository

```bash
git clone https://github.com/YOUR_USERNAME/ESP32-GIF-Player.git
```

Or download ZIP → Extract → Open folder in VS Code.

### 3. Open in PlatformIO

```
VS Code → File → Open Folder → Select project folder
```

PlatformIO will automatically install all required libraries.

### 4. Build & Upload

```
PlatformIO sidebar → General → Build
PlatformIO sidebar → General → Upload
```

> If upload fails, hold the **BOOT** button on ESP32 while clicking Upload.

---

## 📚 Libraries Used

| Library | Version | Purpose |
|---------|---------|---------|
| [Adafruit ST7735](https://github.com/adafruit/Adafruit-ST7735-Library) | ^1.10.4 | TFT display driver |
| [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library) | ^1.11.9 | Graphics primitives |
| [AnimatedGIF](https://github.com/bitbank2/AnimatedGIF) | ^2.1.1 | GIF decode & playback |

All libraries are auto-installed via `platformio.ini`.

---

## 🎨 Adding Your Own GIFs

### Step 1 — Get a GIF

Download from:
- [Giphy](https://giphy.com) — search `naruto run`, `iron man`, etc.
- [Tenor](https://tenor.com)
- Convert a video clip using [ezgif.com/video-to-gif](https://ezgif.com/video-to-gif)

### Step 2 — Install Python dependency

```bash
pip install Pillow
```

### Step 3 — Convert GIF to header file

```bash
python gif_convert.py your_animation.gif
```

Output: `your_animation.h` — a C header with PROGMEM byte array.

### Step 4 — Add to project

Copy `your_animation.h` → `src/` folder, then edit `src/main.cpp`:

```cpp
// 1. Add include at top
#include "your_animation.h"

// 2. Add to gifList[]
const GifEntry gifList[] = {
    // ... existing entries ...
    { your_animation_data,
      sizeof(your_animation_data),
      "My Animation" },
};
```

### Step 5 — Build & Upload

```
PlatformIO → Build → Upload
```

---

## ⚡ Flash Memory Guide

ESP32 Flash limit: **~1966 KB** (with `min_spiffs.csv` partition)

| GIF | Frames | Flash Used |
|-----|--------|-----------|
| Loki | 30 | 335 KB |
| Black Panther | 18 | 211 KB |
| Iron Man | 18 | 153 KB |
| Marvel | 20 | 130 KB |
| Demon Slayer | 18 | 152 KB |
| One Piece | 12 | 147 KB |
| **Total GIFs** | | **1127 KB** |
| Code + Libraries | | ~332 KB |
| **Firmware Total** | | **~1459 KB ✅** |

> If you hit Flash overflow, reduce GIF colors or frames in `gif_convert.py`.

---

## 📁 Project Structure

```
ESP32-GIF-Player/
├── src/
│   ├── main.cpp                         ← Main application code
│   ├── angry_loki_gif.h                 ← GIF data (PROGMEM)
│   ├── black_panther_marvel_gif.h
│   ├── iron_man_marvel_gif.h
│   ├── marvel_cinematic_universe_gif_by_leroy_patterson.h
│   ├── demon_slayer_gif.h
│   └── one_piece_gif.h
├── platformio.ini                       ← PlatformIO config
└── README.md
```

---

## ⚙️ Configuration

In `src/main.cpp`, customize these values:

```cpp
// How long each GIF plays before switching (milliseconds)
#define GIF_PLAY_DURATION  8000    // 8000 = 8 seconds

// Display rotation (0, 1, 2, 3)
tft.setRotation(1);                // 1 = landscape
```

---

## 🐛 Troubleshooting

| Problem | Solution |
|---------|----------|
| Display blank / white screen | Try `tft.setRotation(0)` or `(3)` |
| Upload fails | Hold **BOOT** button during upload |
| Flash overflow error | Reduce `colors` or increase `skip` in `gif_convert.py` |
| GIF looks pixelated | Increase `colors` value (max 256) |
| GIF too small on screen | GIF must be exactly 160×128 — re-run `gif_convert.py` |
| Build error `iCanvasHeight` | Update AnimatedGIF library to v2.1.1+ |

---

## 🚀 How It Works

```
GIF file (.gif)
      │
      ▼
gif_convert.py (Python)
      │  resize to 160×128
      │  optimize palette
      │  encode as C byte array
      ▼
yourname.h (PROGMEM)
      │
      ▼
ESP32 Flash (program memory)
      │
      ▼
AnimatedGIF library decodes frame-by-frame
      │
      ▼
ST7735 TFT displays via SPI (drawRGBBitmap)
      │
      ▼
Auto-cycles every 8 seconds 🎬
```

---

## 👤 Author

**Rafiul Islam**  
IoT & Robotics Engineering — 2nd Year  
University of Frontier Technology, Bangladesh  

[![GitHub](https://img.shields.io/badge/GitHub-@2301012-black?style=flat-square&logo=github)](https://github.com/rafiul254)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-Rafi%20Ul%20Islam-blue?style=flat-square&logo=linkedin)](https://www.linkedin.com/in/rafiul-islam-25sep92004)

---

## 📄 License

This project is licensed under the **MIT License** — feel free to use, modify, and share!

---

<div align="center">

**Made with ❤️ using ESP32 + PlatformIO**

⭐ If you found this helpful, please star the repo!

</div>
