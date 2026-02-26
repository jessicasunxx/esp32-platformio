Generative Art — TTGO T-Display (MILSTEIN)

This project is a generative art sketch for the ESP32 TTGO T-Display used for the Milstein hallway installation.

Files
- `src/main.cpp` — ESP32 sketch that renders a Perlin-like morphing visualization around the text "MILSTEIN".
- `platformio.ini` — project configuration (TFT_eSPI dependency is listed).

Build & Upload (PlatformIO)

1. Build:
```bash
pio run
```
2. Upload (connect your TTGO and press boot if needed):
```bash
pio run -t upload
```

Notes
- The sketch uses `TFT_eSPI`. The `platformio.ini` already references the TTGO setup file.
- For battery runtime: reduce screen brightness and cap frame rate. Disable Wi‑Fi if not needed.
- For the installation: place the device in a small paper envelope, power from a charged battery pack, and set brightness to a comfortable low value.

Creative decisions
- The program draws large text and then uses a smooth trig-based noise function to displace colored blocks sampled from the text area to create a morph/dissolve effect.
- Hue cycles slowly to create a calming color shift appropriate to a hallway installation.

If you want, I can:
- Tune the animation parameters (speed, block size, color palette).
- Add a small web‑config to change the displayed text or sleep times.
- Produce a short demo video and a sample GIF for the README.
