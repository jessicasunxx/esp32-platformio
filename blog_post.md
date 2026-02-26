Title: "MILSTEIN — A Small Generative Moment"

Author: Jessica Sun

Date: February 2026

Summary

A short generative art piece running on an ESP32 TTGO T-Display. The device displays the text "MILSTEIN" and uses smooth noise-driven displacement and slow color cycling to create a calming, breathing visual suitable for a hallway installation.

Artistic Vision

This piece is designed for Milstein's fifth-floor hallway where people pass between classes. The word "MILSTEIN" is chosen to anchor the work in that space — it acts as a familiar signpost that periodically dissolves and reforms. The animation intentionally avoids sharp or aggressive motion; instead, it favors slow morphing and soft color transitions so the display reads as meditative rather than demanding.

How the work is specialized to the space

- Low brightness and slow motion to avoid distracting passersby and to conserve battery life while remaining legible in a hallway.
- Short, single-word text that reads easily from arm's length when the devices are hung at chest/head height.
- Continuous, non-repeating generative behavior: the display never simply loops a pre-rendered video but computes the visuals each frame on-device.

Implementation Summary

- Hardware: ESP32 TTGO T-Display (ST7789, 135×240) powered from a 3.7V Li-ion pack or USB power bank.
- Software: Arduino framework + `TFT_eSPI` library, PlatformIO project.
- Core idea: draw text to the framebuffer, then for each sampled pixel in the text mask compute a smooth time-varying displacement using a cheap trig-based noise function. Color is chosen from an HSV sweep.

What I implemented (repository)

The repo includes:
- `src/main.cpp` — the generative sketch (see `README.md` for build/upload)
- `platformio.ini` — PlatformIO configuration referencing the TTGO setup for `TFT_eSPI`
- `README.md` — quick build/upload and customization notes

Reproducibility / installation steps

1. Clone the repo to your machine.
2. Open the folder in VS Code and install the PlatformIO extension, or install PlatformIO Core via pip.
3. Connect a TTGO T-Display via USB. Ensure the correct serial port is selected (macOS example: `/dev/cu.usbserial-XXXXX`).
4. Build and Upload via PlatformIO (Project Tasks → `ttgo-t1` → Build then Upload) or CLI:

```bash
pio run
pio run -t upload
```

5. For battery operation, reduce brightness with PWM on the backlight pin (example in `README.md`) and increase the frame interval if you need longer runtime.

Technical issues encountered

- Backlight control: some TTGO boards expose a `TFT_BL` pin but the value depends on the `User_Setup` file used by `TFT_eSPI`. If your display appears dim or off, verify the setup file path in `platformio.ini` and try toggling the backlight pin manually in a short test sketch.
- Framebuffer/readPixel performance: reading pixels back from the display is relatively slow. To keep the animation smooth, the sketch samples a downscaled grid (`step = 3`) and draws colored blocks rather than re-rendering every pixel.
- Upload port: on macOS you may need Silicon Labs drivers for CP210x adapters. Use `ls /dev/cu.*` to find the device name and set `upload_port` in `platformio.ini` if necessary.

Visual documentation

- Video: Record a short 20–40s clip of the device running in the installation context (handheld phone video is fine). Upload to YouTube/Vimeo and paste the link below.
- Photos: Include 2–4 stills showing the device in the paper envelope installation and a close-up of the display.

Placeholder links (replace with your actual URLs):
- Repo: https://github.com/YOUR_USERNAME/milstein-esp32
- Demo video: https://youtu.be/YOUR_VIDEO_ID
- Installation photos: add to the blog post or repo `assets/` folder

Reflection and choices

- I prioritized legibility and battery life over heavy visual complexity because the devices need to run unattended for a class period while hanging in a public hallway.
- The generative technique (on-device displacement + hue cycling) scales well across many devices; each device will compute slightly different frames depending on its internal clock, creating a subtly non-uniform installation.

Next steps (optional)

- Add a small web UI or BLE config to edit the displayed text remotely.
- Replace the trig-based noise with a more sophisticated Perlin or Simplex implementation for richer motion.
- Implement a low-power sleep schedule between class periods.

---

Credits: Jessica Sun — Milstein Generative Art, Spring 2026

(Please replace the placeholder repo/video/photo links with your actual files before submission.)
