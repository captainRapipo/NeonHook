# Draws the menu over game footage, with the same sizes and colours as draw() in src/neontrainer.cpp.
# python preview.py <screenshot.png> <footage.mp4> <output folder>      needs: pip install pillow imageio-ffmpeg
# The footage is a 1918x1078 recording whose top 98 rows (a recorder's tooltip) are cut away.
import math, subprocess, sys
from PIL import Image, ImageDraw, ImageFont
import imageio_ffmpeg

SS, ROWS, STARS, FPS = 3, 8, 6, 25
shot, footage, out = sys.argv[1:4]
FONT = {n: ImageFont.truetype('C:/Windows/Fonts/seguisb.ttf', n * SS) for n in (16, 17, 18, 24, 26, 38)}
PINK, VIOLET, PANEL, WHITE, TEXT, DIM, INK, PICKED, OFF, ON = (0xE8307FFF, 0x6D3BF0FF, 0x0F0C1AE6, 0xFFFFFFFF, 0xECE8F6FF,
    0xA9A2C0FF, 0x1A1328FF, 0xF6F2FFFF, 0x4A4560FF, 0x1FC2B0FF)
def rgba(v): return (v >> 24 & 255, v >> 16 & 255, v >> 8 & 255, v & 255)
# '?' a toggle, '*' the stars, '>' opens a page
PAGES = {
    'Main menu': [('Player>', 'Health, police, money and movement'), ('Weapons>', 'Get weapons, never reload'), ('Vehicle>', 'Spawn, repair and boost'),
                  ('Teleport>', 'Waypoint and story places'), ('World>', 'Weather, time and speed')],
    'Player': [('God mode?', 'Nothing can hurt you'), ('Heal', 'Full health and energy'), ('Never wanted?', 'The police ignore you'),
               ('Wanted level*', 'Pick 0 to 6 stars, then press Enter'), ('Add $50,000', 'Fills the wallet, the rest goes to the bank'),
               ('Super jump?', 'Jump much higher'), ('Fast run?', 'Run twice as fast'), ('Unlimited stamina?', ''), ('No ragdoll?', ''), ('Invisible?', '')],
}

def menu(page, sel, on=(), stars=0):
    items = PAGES[page]; count = len(items); rows = min(count, ROWS); first = max(0, min(sel - ROWS // 2, count - rows))
    im = Image.new('RGBA', (640 * SS, 860 * SS)); d = ImageDraw.Draw(im)
    def box(x, y, w, h, c, r=0): d.rounded_rectangle([x*SS, y*SS, (x+w)*SS-1, (y+h)*SS-1], r*SS, fill=rgba(c))
    def text(t, x, y, n, c, anchor='la'): d.text((x*SS, y*SS), t, font=FONT[n], fill=rgba(c), anchor=anchor)
    left, top, width, banner, gap, rowh, foot, pad, rnd = 72, 130, 480, 104, 10, 54, 80, 28, 14
    right = left + width - pad; lst = top + banner + gap; lh = rowh * rows
    box(left, top, width, banner + gap + lh + gap + foot, PANEL, rnd)
    fade = Image.new('RGBA', (width * SS, 1)); a, b = rgba(PINK), rgba(VIOLET)
    for x in range(width * SS): fade.putpixel((x, 0), tuple(round(a[i] + (b[i] - a[i]) * x / (width * SS)) for i in range(4)))
    mask = Image.new('L', (width * SS, banner * SS)); m = ImageDraw.Draw(mask)
    m.rounded_rectangle([0, 0, width*SS-1, (banner+rnd)*SS], rnd*SS, fill=255)
    im.paste(fade.resize(mask.size), (left * SS, top * SS), mask)
    text('Neon Trainer', left+pad, top+18, 17, WHITE); text(page, left+pad, top+40, 38, WHITE)
    text(f'{sel+1} / {count}', right, top+58, 18, WHITE, 'ra')
    for n in range(rows):
        i = first + n; name = items[i][0]; kind = name[-1] if name[-1] in '>?*' else ''; name = name.rstrip('>?*')
        y = lst + rowh * n; mid = y + rowh / 2; s = i == sel
        if s: box(left+gap, y, width-2*gap, rowh, PICKED, 10)
        text(name, left+pad, mid-16, 24, INK if s else TEXT)
        if kind == '?':
            o = name in on; box(right-46, mid-13, 46, 26, ON if o else OFF, 13); box(right-(23 if o else 43), mid-10, 20, 20, WHITE, 10)
        elif kind == '*':
            for k in range(STARS):
                cx = right - 12 - 29 * (STARS - 1 - k); R = 12
                pts = [((cx + math.sin(q*math.pi/5) * (R*.45 if q % 2 else R)) * SS, (mid - math.cos(q*math.pi/5) * (R*.45 if q % 2 else R)) * SS) for q in range(10)]
                d.polygon(pts, fill=rgba((PINK if s else WHITE) if k < stars else (0xD1CCDCFF if s else OFF)))
        elif kind == '>': text('>', right, mid-16, 24, INK if s else DIM, 'ra')
    if count > rows:
        part = max(24, lh * rows / count); box(left+width-7, lst + (lh-part) * first / (count-rows), 4, part, DIM, 2)
    y = lst + lh + gap; box(left+pad, y, width-2*pad, 1, 0x33303DFF)
    text(items[sel][1], left+pad, y+12, 18, TEXT)
    text('Left / Right  stars     Enter  apply     Backspace  back' if items[sel][0].endswith('*') else 'Enter  select     Backspace  back     F4  close', left+pad, y+42, 16, DIM)
    return im.resize((640, 860), Image.LANCZOS)

def keycap(key):  # which key is pressed: part of the video, not of the trainer
    o = Image.new('RGBA', (400 * SS, 70 * SS)); d = ImageDraw.Draw(o); w = d.textlength(key, font=FONT[26]) + 44 * SS
    d.rounded_rectangle([0, 0, w, 58 * SS], 10 * SS, fill=(255, 255, 255, 240)); d.text((w / 2, 29 * SS), key, font=FONT[26], fill=rgba(INK), anchor='mm')
    return o.resize((400, 70), Image.LANCZOS)

G = ('God mode',)
hero = Image.open(shot).convert('RGB').resize((1920, 1080)); m = menu('Player', 3, G, 6); hero.paste(m, (0, 0), m); hero.save(f'{out}/menu.jpg', quality=90)

steps = [(None, None, .8), (('Main menu', 0), 'F4', 1.3), (('Player', 0), 'Enter', 1.0), (('Player', 0, G), 'Enter', 1.2)]
steps += [(('Player', n, G), 'Down', .4) for n in (1, 2)] + [(('Player', 3, G), 'Down', .7)]
steps += [(('Player', 3, G, n), 'Right', .28) for n in range(1, 6)] + [(('Player', 3, G, 6), 'Right', .7), (('Player', 3, G, 6), 'Enter', 1.1)]
steps += [(('Player', 4, G, 6), 'Down', .7), (('Player', 4, G, 6), 'Enter', 1.2), (('Main menu', 0), 'Backspace', .9), (None, 'F4', .8)]
ff = imageio_ffmpeg.get_ffmpeg_exe()
src = subprocess.Popen([ff, '-loglevel', 'error', '-i', footage, '-vf', f'crop=1742:980:0:98,scale=1920:1080,fps={FPS}', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], stdout=subprocess.PIPE)
dst = subprocess.Popen([ff, '-y', '-loglevel', 'error', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-s', '1920x1080', '-r', str(FPS), '-i', '-',
                        '-c:v', 'libx264', '-preset', 'veryfast', '-crf', '23', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', f'{out}/demo.mp4'], stdin=subprocess.PIPE)
for state, key, secs in steps:
    over = menu(*state) if state else None; cap = keycap(key) if key else None
    for i in range(round(secs * FPS)):
        im = Image.frombytes('RGB', (1920, 1080), src.stdout.read(1920 * 1080 * 3))
        if over: im.paste(over, (0, 0), over)
        if cap and (i < 9 or secs < .5): im.paste(cap, (580, 160), cap)
        dst.stdin.write(im.tobytes())
src.kill(); dst.stdin.close(); assert dst.wait() == 0
subprocess.run([ff, '-y', '-loglevel', 'error', '-i', f'{out}/demo.mp4', '-vf', 'fps=12,scale=800:-1:flags=lanczos', '-c:v', 'libwebp_anim', '-loop', '0', '-q:v', '55', '-compression_level', '4', f'{out}/demo.webp'], check=True)
