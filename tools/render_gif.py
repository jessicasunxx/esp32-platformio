from PIL import Image, ImageDraw, ImageFont
import math
import os

W, H = 240, 135
TEXT = "MILSTEIN"
FRAMES = 60
STEP = 3

def smoothNoise(x, y, t):
    return (math.sin(x * 0.08 + t * 0.012) + math.cos(y * 0.06 - t * 0.009)) * 0.5

def hsv_to_rgb(h, s, v):
    i = int(h*6)
    f = h*6 - i
    p = v*(1-s)
    q = v*(1-f*s)
    t = v*(1-(1-f)*s)
    i = i%6
    if i==0: r,g,b = v,t,p
    elif i==1: r,g,b = q,v,p
    elif i==2: r,g,b = p,v,t
    elif i==3: r,g,b = p,q,v
    elif i==4: r,g,b = t,p,v
    else: r,g,b = v,p,q
    return int(r*255), int(g*255), int(b*255)

os.makedirs('assets', exist_ok=True)

# prepare font
try:
    font = ImageFont.truetype("/Library/Fonts/Arial.ttf", 40)
except:
    font = ImageFont.load_default()

frames = []
for f in range(FRAMES):
    t = f / 10.0
    img = Image.new('RGB', (W, H), (0,0,0))
    draw = ImageDraw.Draw(img)
    # draw text mask in white on a separate image
    mask = Image.new('L', (W, H), 0)
    md = ImageDraw.Draw(mask)
    w, h = md.textsize(TEXT, font=font)
    md.text(((W-w)/2, (H-h)/2), TEXT, fill=255, font=font)

    hueBase = (t * 0.05) % 1.0

    for y in range(0, H, STEP):
        for x in range(0, W, STEP):
            if mask.getpixel((x,y)) == 0:
                continue
            n = smoothNoise(x, y, t)
            dx = int(n * 10.0)
            dy = int(math.sin(n * math.pi + t * 0.08) * 6.0)
            hue = (hueBase + x / float(W)) % 1.0
            col = hsv_to_rgb(hue, 0.8, 0.9)
            px = min(max(x + dx, 0), W-STEP)
            py = min(max(y + dy, 0), H-STEP)
            draw.rectangle([px, py, px+STEP-1, py+STEP-1], fill=col)

    frames.append(img)

out_path = 'assets/milstein_demo.gif'
frames[0].save(out_path, save_all=True, append_images=frames[1:], duration=80, loop=0, optimize=True)
print('Saved', out_path)
