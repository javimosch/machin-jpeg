# generates a realistic 4K test JPEG (gradient + noise + shapes)
import sys
from PIL import Image, ImageDraw
import random
random.seed(42)
W, H = 3840, 2160
img = Image.new('RGB', (W, H))
px = img.load()
for y in range(0, H, 2):
    for x in range(0, W, 2):
        r = (x * 255 // W + random.randint(0, 20)) % 256
        g = (y * 255 // H + random.randint(0, 20)) % 256
        b = ((x + y) * 128 // (W + H) + random.randint(0, 30)) % 256
        px[x, y] = (r, g, b)
        if x + 1 < W: px[x + 1, y] = (r, g, b)
        if y + 1 < H:
            px[x, y + 1] = (r, g, b)
            if x + 1 < W: px[x + 1, y + 1] = (r, g, b)
d = ImageDraw.Draw(img)
random.seed(7)
for _ in range(200):
    x0 = random.randint(0, W - 200)
    y0 = random.randint(0, H - 200)
    c = (random.randint(0, 255), random.randint(0, 255), random.randint(0, 255))
    d.ellipse([x0, y0, x0 + random.randint(20, 200), y0 + random.randint(20, 200)], fill=c)
img.save(sys.argv[1] if len(sys.argv) > 1 else 'test4k.jpg', quality=88)
print('saved')
