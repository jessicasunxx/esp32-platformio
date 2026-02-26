#include <TFT_eSPI.h>
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();

// Simple smooth pseudo-noise using sin/cos (cheap and visually pleasing)
float smoothNoise(float x, float y, float t) {
  return (sinf(x * 0.08f + t * 0.0012f) + cosf(y * 0.06f - t * 0.0009f)) * 0.5f;
}

// HSV to 16-bit color (565)
uint16_t hsvTo565(float h, float s, float v) {
  int hi = int(h * 6.0f) % 6;
  float f = h * 6.0f - floor(h * 6.0f);
  float p = v * (1.0f - s);
  float q = v * (1.0f - f * s);
  float r, g, b;
  switch (hi) {
    case 0: r = v; g = q; b = p; break;
    case 1: r = q; g = v; b = p; break;
    case 2: r = p; g = v; b = q; break;
    case 3: r = p; g = q; b = v; break;
    case 4: r = q; g = p; b = v; break;
    default: r = v; g = p; b = q; break;
  }
  uint8_t R = uint8_t(r * 31) & 0x1F;
  uint8_t G = uint8_t(g * 63) & 0x3F;
  uint8_t B = uint8_t(b * 31) & 0x1F;
  return (R << 11) | (G << 5) | B;
}

void setup() {
  tft.init();
  tft.setRotation(1); // landscape-ish for TTGO T-Display
  tft.fillScreen(TFT_BLACK);
  tft.setSwapBytes(true);

  // Draw static large text once to the screen
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(4);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("MILSTEIN", tft.width() / 2, tft.height() / 2);
}

void loop() {
  static unsigned long lastFrame = 0;
  unsigned long now = millis();
  if (now - lastFrame < 40) return; // ~25 FPS
  lastFrame = now;

  // subtle hue shift over time
  float hueBase = fmodf(now * 0.00005f, 1.0f);

  // Downsample the processing grid for speed
  const int step = 3;
  for (int y = 0; y < tft.height(); y += step) {
    for (int x = 0; x < tft.width(); x += step) {
      // Read the pixel previously drawn (the text) by reading from the display
      uint16_t c = tft.readPixel(x, y);
      if (c == 0) continue; // background assumed black -> skip

      // Compute a noise offset
      float n = smoothNoise((float)x, (float)y, (float)now);
      int dx = int(n * 10.0f);
      int dy = int(sinf(n * 3.14f + now * 0.0008f) * 6.0f);

      // color varies by x + global hue
      float hue = fmodf(hueBase + (float)x / (float)tft.width(), 1.0f);
      uint16_t col = hsvTo565(hue, 0.8f, 0.9f);

      // Draw a small filled rectangle (block) at displaced position
      int px = constrain(x + dx, 0, tft.width() - step);
      int py = constrain(y + dy, 0, tft.height() - step);
      tft.fillRect(px, py, step, step, col);
    }
  }

  // occasionally clear and re-draw original text to keep shape legible
  if ((now / 3000) % 2 == 0) {
    tft.fillRect(0, 0, tft.width(), tft.height(), TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(4);
    tft.setTextDatum(MC_DATUM);
    tft.drawString("MILSTEIN", tft.width() / 2, tft.height() / 2);
  }
}