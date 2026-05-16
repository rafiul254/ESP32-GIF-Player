/**
 * ╔══════════════════════════════════════════════════════════╗
 * ║    ESP32 FULLSCREEN GIF Player v2 — ST7735 (160x128)     ║
 * ║                                                          ║
 * ║  ✓ 160x128 — display পুরোটা ভরে যাবে                   ║
 * ║  ✓ High quality (128-256 colors per GIF)                 ║
 * ║  ✓ Auto-change: প্রতি 8 সেকেন্ডে next GIF              ║
 * ║  ✓ AnimatedGIF library — smooth playback                 ║
 * ╚══════════════════════════════════════════════════════════╝
 *
 * WIRING:
 *   ST7735 CLK/SCL → GPIO 18
 *   ST7735 SDA     → GPIO 23
 *   ST7735 CS      → GPIO 5
 *   ST7735 RS/DC   → GPIO 2
 *   ST7735 RST     → GPIO 4
 *   ST7735 VCC     → 3.3V
 *   ST7735 GND     → GND
 */

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <AnimatedGIF.h>

// ── GIF Header Files ──────────────────────────────────────
#include "angry_loki_gif.h"
#include "black_panther_marvel_gif.h"
#include "iron_man_marvel_gif.h"
#include "marvel_cinematic_universe_gif_by_leroy_patterson.h"
#include "demon_slayer_gif.h"
#include "one_piece_gif.h"

// ═══════════════════════════════════════════════════════════
// PINS
// ═══════════════════════════════════════════════════════════
#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4

#define SCREEN_W 160
#define SCREEN_H 128

// ═══════════════════════════════════════════════════════════
// OBJECTS
// ═══════════════════════════════════════════════════════════
Adafruit_ST7735 tft       = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);
AnimatedGIF     gifPlayer;

// ═══════════════════════════════════════════════════════════
// GIF LIST
// ═══════════════════════════════════════════════════════════
struct GifEntry {
    const uint8_t* data;
    size_t         size;
    const char*    name;
};

const GifEntry gifList[] = {
    { angry_loki_gif_data,
      sizeof(angry_loki_gif_data),
      "Loki" },
    { black_panther_marvel_gif_data,
      sizeof(black_panther_marvel_gif_data),
      "Black Panther" },
    { iron_man_marvel_gif_data,
      sizeof(iron_man_marvel_gif_data),
      "Iron Man" },
    { marvel_cinematic_universe_gif_by_leroy_patterson_data,
      sizeof(marvel_cinematic_universe_gif_by_leroy_patterson_data),
      "Marvel" },
    { demon_slayer_gif_data,
      sizeof(demon_slayer_gif_data),
      "Demon Slayer" },
    { one_piece_gif_data,
      sizeof(one_piece_gif_data),
      "One Piece" },
};
const int GIF_COUNT = sizeof(gifList) / sizeof(gifList[0]);

int           curIdx      = 0;
#define GIF_PLAY_DURATION 8000    // 8 সেকেন্ড per GIF
unsigned long gifStartTime = 0;

// ═══════════════════════════════════════════════════════════
// GIF DRAW CALLBACK — FULLSCREEN (no centering offset)
// GIF exactly 160x128 বানানো হয়েছে → offset = 0
// ═══════════════════════════════════════════════════════════
void GIFDraw(GIFDRAW* pDraw) {
    uint8_t*  s       = pDraw->pPixels;
    uint16_t* palette = pDraw->pPalette;

    int y = pDraw->iY + pDraw->y;
    if (y >= SCREEN_H) return;

    int iWidth = pDraw->iWidth;
    if (iWidth > SCREEN_W) iWidth = SCREEN_W;
    if (iWidth <= 0) return;

    // RGB565 row buffer
    static uint16_t rowBuf[160];

    if (pDraw->ucHasTransparency) {
        uint8_t t = pDraw->ucTransparent;
        for (int i = 0; i < iWidth; i++)
            rowBuf[i] = (s[i] == t) ? 0x0000 : palette[s[i]];
    } else {
        for (int i = 0; i < iWidth; i++)
            rowBuf[i] = palette[s[i]];
    }

    // x=0, y=row → fullscreen, কোনো offset নেই!
    tft.drawRGBBitmap(pDraw->iX, y, rowBuf, iWidth, 1);
}

// ═══════════════════════════════════════════════════════════
// TRANSITION — fast wipe effect
// ═══════════════════════════════════════════════════════════
void transitionWipe() {
    for (int x = 0; x < SCREEN_W; x += 8) {
        tft.fillRect(x, 0, 8, SCREEN_H, 0x0000);
        delayMicroseconds(400);
    }
}

// ═══════════════════════════════════════════════════════════
// LOAD GIF
// ═══════════════════════════════════════════════════════════
void loadGif(int idx) {
    gifPlayer.close();
    transitionWipe();

    const GifEntry& g = gifList[idx];
    Serial.printf("[GIF] → %s (%u bytes)\n", g.name, g.size);

    if (!gifPlayer.open((uint8_t*)g.data, g.size, GIFDraw)) {
        tft.fillScreen(0x0000);
        tft.setTextColor(0xF800);
        tft.setTextSize(1);
        tft.setCursor(10, 55);
        tft.print("Error: ");
        tft.print(g.name);
        Serial.println("[GIF] ERROR!");
        return;
    }

    Serial.printf("[GIF] OK %dx%d\n",
                  gifPlayer.getCanvasWidth(),
                  gifPlayer.getCanvasHeight());
}

// ═══════════════════════════════════════════════════════════
// BOOT SCREEN
// ═══════════════════════════════════════════════════════════
void showBootScreen() {
    tft.fillScreen(0x0000);
    tft.setTextWrap(false);

    // Title
    tft.setTextColor(0x07FF);
    tft.setTextSize(2);
    tft.setCursor(10, 6);
    tft.print("GIF Player");
    tft.drawFastHLine(10, 27, 140, 0x07FF);

    // GIF list — প্রতিটা আলাদা রঙে
    uint16_t cols[] = {
        0xF81F,  // magenta  — Loki
        0x7BEF,  // silver   — Black Panther
        0xF800,  // red      — Iron Man
        0xFFE0,  // yellow   — Marvel
        0x07FF,  // cyan     — Demon Slayer
        0x07E0,  // green    — One Piece
    };

    tft.setTextSize(1);
    int y = 34;
    for (int i = 0; i < GIF_COUNT; i++) {
        tft.setTextColor(cols[i]);
        tft.setCursor(8, y);
        tft.printf("%d. %s", i + 1, gifList[i].name);
        y += 13;
    }

    tft.setTextColor(0x4208);
    tft.setCursor(8, 118);
    tft.print("Auto: 8s per GIF");
    delay(3000);
}

// ═══════════════════════════════════════════════════════════
// SETUP
// ═══════════════════════════════════════════════════════════
void setup() {
    Serial.begin(115200);
    Serial.println("\n[BOOT] ESP32 Fullscreen GIF Player v2");
    Serial.printf("[BOOT] %d GIFs | 160x128 fullscreen\n", GIF_COUNT);

    tft.initR(INITR_BLACKTAB);
    tft.setRotation(1);
    tft.fillScreen(0x0000);

    showBootScreen();

    gifPlayer.begin(LITTLE_ENDIAN_PIXELS);

    loadGif(0);
    gifStartTime = millis();

    Serial.println("[BOOT] Playing! Auto-change every 8s.");
}

// ═══════════════════════════════════════════════════════════
// LOOP
// ═══════════════════════════════════════════════════════════
void loop() {
    // ── Auto change ───────────────────────────────────────
    if (millis() - gifStartTime >= GIF_PLAY_DURATION) {
        curIdx = (curIdx + 1) % GIF_COUNT;
        Serial.printf("[AUTO] → [%d] %s\n",
                      curIdx, gifList[curIdx].name);
        loadGif(curIdx);
        gifStartTime = millis();
        return;
    }

    // ── Play frame (non-blocking) ─────────────────────────
    int delayMs = 0;
    if (gifPlayer.playFrame(false, &delayMs) == false) {
        gifPlayer.reset();
    }

    // Frame delay — auto-timer check করতে করতে wait করো
    unsigned long frameEnd = millis() + max(delayMs, 0);
    while (millis() < frameEnd) {
        if (millis() - gifStartTime >= GIF_PLAY_DURATION) break;
        delay(5);
    }
}
