# Draws the menu over game footage, with the same sizes and colours as draw() in src/neontrainer.cpp.
# python preview.py <screenshot.png> <footage.mp4> <output folder>      needs: pip install pillow imageio-ffmpeg
# The footage is a 1918x1078 recording whose top 98 rows (a recorder's tooltip) are cut away.
import math, os, re, subprocess, sys
from PIL import Image, ImageDraw, ImageFont
import imageio_ffmpeg

SS, ROWS, STARS, FPS = 3, 8, 6, 25
shot, footage, out = sys.argv[1:4]
FONT = {n: ImageFont.truetype('C:/Windows/Fonts/seguisb.ttf', n * SS) for n in (14, 17, 23, 26)}
PINK, VIOLET, PANEL, WHITE, TEXT, DIM, INK, PICKED, OFF, ON = (0xE8307FFF, 0x6D3BF0FF, 0x0F0C1AE6, 0xFFFFFFFF, 0xECE8F6FF,
    0xA9A2C0FF, 0x1A1328FF, 0xF6F2FFFF, 0x4A4560FF, 0x1FC2B0FF)
GROUPS = [g for g in re.findall(r'\{"([^"]+)", kW\d+,', open(f'{os.path.dirname(os.path.abspath(__file__))}/../third_party/vicehook/data/weaponlist.h').read())]
def rgba(v): return (v >> 24 & 255, v >> 16 & 255, v >> 8 & 255, v & 255)
HINT = 'Enter: select    Backspace: back'
# '?' a toggle, '*' the stars, '>' opens a page
PAGES = {
    'Neon Trainer': [('Player>', 'Health, police, money and movement'), ('Weapons>', 'Get weapons, never reload'), ('Vehicle>', 'Spawn, repair and boost'),
                  ('Teleport>', 'Waypoint and story places'), ('World>', 'Weather, time and speed'),
                  ('Bodyguards>', 'They follow you and fight for you'), ('Settings>', 'Mouse and saved settings')],
    'Player': [('God mode?', 'Nothing can hurt you'), ('Heal', 'Full health and energy'), ('Fill up>', 'Zombix, adrenaline, ammo, armor'), ('Clothes>', 'Random outfits, or pick one'), ('Hair and beard>', 'Hairstyles, beards and their colors'), ('Never wanted?', 'The police ignore you'),
               ('Wanted level*', 'Pick 0 to 6 stars, then press Enter'), ('No police heat?', 'No search area after the stars'), ('Add $50,000', 'Wallet first, then the bank'), ('Remove $50,000', 'From the wallet only, not the bank'),
               ('Super jump?', 'Jump much higher'), ('Fast run?', 'Run twice as fast'), ('Unlimited stamina?', ''), ('Unlimited focus?', 'Slow time down for as long as you like'), ('No ragdoll?', ''), ('Invisible?', '')],
    'Clothes': [('Random GTA Fits', 'From the top fits on gtafits.com'), ('Random by style>', 'Casual, sporty, street, luxury...'), ('Mix and match', 'Top, legs and shoes from all outfits'), ('Random from all clothes', "Anything from the game's clothes"),
                ('My own look', 'Your clothes and hair as they were'), ('Remove extras', 'Hat, glasses, mask, jewelry, jacket'), ('Favorite looks>', 'Save what you wear, put it on later'),
                ('Add to my wardrobe', 'For good, so back up your save first'), ("Jason's outfits>", 'Pick one yourself'), ("Lucia's outfits>", 'Pick one yourself')],
    "Lucia's outfits": [(n, by) for n, by in re.findall(r'\{"([^"]+)", "(By [^"]+)", kLucia', open(f'{os.path.dirname(os.path.abspath(__file__))}/../src/outfits.h').read())],
    'Random by style': [('Casual', 'For every day'), ('Sporty', 'Jerseys, joggers and sneakers'), ('Street', 'Baggy, racing jackets, hoodies'), ('Luxury', 'Suits, silk and heels'), ('Night out', 'For the clubs of Vice City'),
                        ('Western', 'Cowboy hats and boots'), ('Tactical', 'Body armor, cargos and masks'), ('Rock and biker', 'Leather, denim and boots'), ('Summer', 'Hawaiian shirts and shorts')],
    'Hair and beard': [('Random hair', 'A new hairstyle and color'), ("Jason's hairstyles>", 'Pick one yourself'), ("Lucia's hairstyles>", 'Pick one yourself'), ('Hair color>', 'Pick a hairstyle first'),
                       ('Beard>', 'Only for Jason'), ('Beard color>', 'Pick a beard first'), ('My own look', 'Your clothes and hair as they were'), ('Favorite hair>', 'Save your hair, pick it again later'),
                       ('Keep my hair?', 'Your hair comes back after a load')],
    'Fill up': [('Fill everything', 'Health and all of the below'), ('Fill Zombix', 'Up to 5, the most you can carry'), ('Fill adrenaline', 'Up to 3, the most you can carry'),
                ('Fill ammo', 'For every gun you have'), ('Fill armor', 'Wear body armor first'), ('Fill focus', 'The bar that slows time down')],
    'Weapons': [('Give all weapons', 'Every weapon in the list below'), ('No reload?', 'The clip never runs out')] + [(n + '>', HINT) for n in GROUPS],
    'Vehicle': [('Spawn vehicle>', 'Every vehicle, by type'), ('Wanted cars>', "Randy's, Wyman's and Moses's lists"), ('Track this car', 'Your car on the map, on or off'), ('Remove all trackers', 'Take all car icons off the map'),
                ('Repair and clean', 'Like new, inside and out'), ('Flip upright', 'Back on its wheels'), ('Indestructible vehicle?', 'No dents, no flat tyres'),
                ('Boost keys (Num 9 / Num 3)?', 'Hold Num 9 to speed up, Num 3 stops'), ('Auto-drive>', 'The car drives itself'), ('Favorite cars>', 'Save your car with its paint and parts')],
    'Auto-drive': [('Drive to waypoint', 'W, A, S, D or Space: you drive again'), ('Cruise around', 'Anywhere, until you take the wheel'), ('Fast driving?', 'Off: keeps to the traffic rules'), ('Stop', 'The car rolls to a stop')],
    'Bodyguards': [('Call a bodyguard', 'Up to 6, they follow and fight for you'), ('Bring them to me', 'All of them, to where you are'), ('Their weapon>', 'For the next ones you call'), ('Bodyguards god mode?', 'Nothing can hurt them'), ('Send them home', 'They all leave')],
    "Randy's wish list": [(n, HINT) for n in re.findall(r'\{"([^"]+)", "', re.search(r'kRandy\[\] = \{(.*?)\};', open(f'{os.path.dirname(os.path.abspath(__file__))}/../src/neontrainer.cpp', encoding='utf8').read(), re.S)[1])],
    'Spawn vehicle': [('Enter spawned vehicle?', 'Sit in it as soon as it appears'), ('Tracker on spawned cars?', 'A car icon on the map follows it')] + [(f'Cars: {n}>', HINT) for n in
                ('classic', 'compact', 'convertible', 'coupe', 'custom', 'electric', 'hyper', 'luxury', 'muscle', 'off-road', 'pickup', 'sedan', 'sport', 'sport-classic', 'super', 'suv')] + [('', '')] * 29,
    'Cars: pickup': [(n, HINT) for n in ('Bison', 'Bison 1800', 'Bison 3800', 'Bison 900', 'Bobcatxl', 'Caracara 4x4', 'Contender', 'Crawler', 'Declasse 500', 'Ganado', 'Kamacho', 'Montagnepu', 'Picador', 'Rancher')] + [('', '')] * 9,
    'Weather': [(n, HINT) for n in ('Let the game choose', 'Sunny', 'Clear and hot', 'Cloudy', 'Overcast', 'Dark overcast', 'Mist', 'Fog', 'Drizzle', 'Rain', 'Shower', 'Thunder', 'Thunderstorm', 'Hurricane', 'Sandstorm')],
}

def menu(page, sel, on=(), stars=0, big=False):
    items = PAGES[page]; count = len(items); rows = min(count, ROWS); first = max(0, min(sel - ROWS // 2, count - rows))
    im = Image.new('RGBA', (640 * SS, 860 * SS)); d = ImageDraw.Draw(im)
    def box(x, y, w, h, c, r=0): d.rounded_rectangle([x*SS, y*SS, (x+w)*SS-1, (y+h)*SS-1], r*SS, fill=rgba(c))
    def text(t, x, y, n, c, anchor='la'): d.text((x*SS, y*SS), t, font=FONT[n], fill=rgba(c), anchor=anchor)
    left, top, width, banner, gap, rowh, foot, pad, rnd = 40, 48, 320, 46, 6, 34, 32, 18, 10
    right = left + width - pad; lst = top + banner + gap; lh = rowh * rows
    box(left, top, width, banner + gap + lh + gap + foot, PANEL, rnd)
    fade = Image.new('RGBA', (width * SS, 1)); a, b = rgba(PINK), rgba(VIOLET)
    for x in range(width * SS): fade.putpixel((x, 0), tuple(round(a[i] + (b[i] - a[i]) * x / (width * SS)) for i in range(4)))
    mask = Image.new('L', (width * SS, banner * SS)); m = ImageDraw.Draw(mask)
    m.rounded_rectangle([0, 0, width*SS-1, (banner+rnd)*SS], rnd*SS, fill=255)
    im.paste(fade.resize(mask.size), (left * SS, top * SS), mask)
    text(page, left+pad, top+8, 23, WHITE)
    text(f'{sel+1} / {count}', right, top+15, 14, WHITE, 'ra')
    for n in range(rows):
        i = first + n; name = items[i][0]; kind = name[-1] if name[-1:] and name[-1] in '>?*' else ''; name = name.rstrip('>?*')
        y = lst + rowh * n; mid = y + rowh / 2; s = i == sel
        if s: box(left+gap, y, width-2*gap, rowh, PICKED, 7)
        text(name, left+pad, mid-12, 17, INK if s else TEXT)
        if kind == '?':
            o = name in on; box(right-32, mid-9, 32, 18, ON if o else OFF, 9); box(right-(16 if o else 30), mid-7, 14, 14, WHITE, 7)
        elif kind == '*':
            for k in range(STARS):
                cx = right - 8 - 19 * (STARS - 1 - k); R = 8
                pts = [((cx + math.sin(q*math.pi/5) * (R*.45 if q % 2 else R)) * SS, (mid - math.cos(q*math.pi/5) * (R*.45 if q % 2 else R)) * SS) for q in range(10)]
                d.polygon(pts, fill=rgba((PINK if s else WHITE) if k < stars else (0xD1CCDCFF if s else OFF)))
        elif kind == '>': text('>', right, mid-12, 17, INK if s else DIM, 'ra')
    if count > rows:
        part = max(18, lh * rows / count); box(left+width-5, lst + (lh-part) * first / (count-rows), 3, part, DIM, 1.5)
    y = lst + lh + gap; box(left+pad, y, width-2*pad, 1, 0x33303DFF)
    text(items[sel][1], left+pad, y+7, 14, DIM)
    return im if big else im.resize((640, 860), Image.LANCZOS)

def keycap(key):  # which key is pressed: part of the video, not of the trainer
    o = Image.new('RGBA', (400 * SS, 70 * SS)); d = ImageDraw.Draw(o); w = d.textlength(key, font=FONT[26]) + 44 * SS
    d.rounded_rectangle([0, 0, w, 58 * SS], 10 * SS, fill=(255, 255, 255, 240)); d.text((w / 2, 29 * SS), key, font=FONT[26], fill=rgba(INK), anchor='mm')
    return o.resize((400, 70), Image.LANCZOS)

G = ('God mode',)
hero = Image.open(shot).convert('RGB').resize((1920, 1080)); m = menu('Player', 6, G, 6); hero.paste(m, (0, 0), m); hero.save(f'{out}/menu.jpg', quality=90)

# One picture of each menu, at twice the size, all with the same height
back = Image.open(shot).convert('RGB').resize((5760, 3240)).crop((0, 0, 1200, 1290))
for name, state in {'fill': ('Fill up', 0), 'player': ('Player', 6, G, 6), 'randy': ("Randy's wish list", 4), 'vehicle': ('Vehicle', 1, ('Indestructible vehicle',)),
                    'weapons': ('Weapons', 0, ('No reload',)), 'focus': ('Player', 13, ('God mode', 'Unlimited stamina', 'Unlimited focus'), 0), 'weather': ('Weather', 12), 'clothes': ('Clothes', 7), 'hair': ('Hair and beard', 8, ('Keep my hair',)), 'style': ('Random by style', 3), 'outfits': ("Lucia's outfits", 5), 'spawn': ('Spawn vehicle', 2, ('Enter spawned vehicle', 'Tracker on spawned cars')), 'cars': ('Cars: pickup', 5), 'menu': ('Neon Trainer', 5), 'guards': ('Bodyguards', 0, ('Bodyguards god mode',)), 'drive': ('Auto-drive', 0)}.items():
    im = back.copy(); m = menu(*state, big=True); im.paste(m, (0, 0), m); im.resize((800, 860), Image.LANCZOS).save(f'{out}/example-{name}.jpg', quality=88)

steps = [(None, None, .8), (('Neon Trainer', 0), 'F4', 1.3), (('Player', 0), 'Enter', 1.0), (('Player', 0, G), 'Enter', 1.2)]
steps += [(('Player', n, G), 'Down', .4) for n in (1, 2, 3, 4, 5)] + [(('Player', 6, G), 'Down', .7)]
steps += [(('Player', 6, G, n), 'Right', .28) for n in range(1, 6)] + [(('Player', 6, G, 6), 'Right', .7), (('Player', 6, G, 6), 'Enter', 1.1)]
steps += [(('Player', 7, G, 6), 'Down', .4), (('Player', 8, G, 6), 'Down', .7), (('Player', 8, G, 6), 'Enter', 1.2), (('Neon Trainer', 0), 'Backspace', .9), (None, 'F4', .8)]
ff = imageio_ffmpeg.get_ffmpeg_exe()
src = subprocess.Popen([ff, '-loglevel', 'error', '-i', footage, '-vf', f'crop=1742:980:0:98,scale=1920:1080,fps={FPS}', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], stdout=subprocess.PIPE)
dst = subprocess.Popen([ff, '-y', '-loglevel', 'error', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-s', '1920x1080', '-r', str(FPS), '-i', '-',
                        '-c:v', 'libx264', '-preset', 'veryfast', '-crf', '23', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', f'{out}/demo.mp4'], stdin=subprocess.PIPE)
for state, key, secs in steps:
    over = menu(*state) if state else None; cap = keycap(key) if key else None
    for i in range(round(secs * FPS)):
        im = Image.frombytes('RGB', (1920, 1080), src.stdout.read(1920 * 1080 * 3))
        if over: im.paste(over, (0, 0), over)
        if cap and (i < 9 or secs < .5): im.paste(cap, (385, 56), cap)
        dst.stdin.write(im.tobytes())
src.kill(); dst.stdin.close(); assert dst.wait() == 0
subprocess.run([ff, '-y', '-loglevel', 'error', '-i', f'{out}/demo.mp4', '-vf', 'fps=12,scale=800:-1:flags=lanczos', '-c:v', 'libwebp_anim', '-loop', '0', '-q:v', '55', '-compression_level', '4', f'{out}/demo.webp'], check=True)
