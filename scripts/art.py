# Original art for the README. Usage: art.py <folder>, writes banner.html, install.html, features.html and whatsnew.html (which shows the menus in ../../media)
import math,random,sys
from pathlib import Path
out=Path(sys.argv[1])
random.seed(6)
W,H=1600,560; hz=400
def palm(x,y,h,lean,s):
    tx,ty=x+lean,y-h
    o=f'<path d="M{x-7*s} {y} Q{x+lean*.25-4*s} {y-h*.55} {tx-3*s} {ty} L{tx+3*s} {ty} Q{x+lean*.25+6*s} {y-h*.55} {x+7*s} {y}Z"/>'
    for a,l in [(-172,92),(-150,100),(-125,84),(-95,66),(-60,82),(-32,100),(-8,94),(14,74),(168,74)]:
        r=math.radians(a); l*=s; ex,ey=tx+math.cos(r)*l,ty+math.sin(r)*l*.62+l*.34; cx,cy=tx+math.cos(r)*l*.5,ty+math.sin(r)*l*.75-l*.16
        o+=f'<path d="M{tx} {ty} Q{cx} {cy} {ex} {ey} Q{cx+2*s} {cy+l*.24} {tx} {ty+5*s}Z"/>'
    return o
sky='';x=0
while x<W:
    w=random.choice([26,34,44,58]); h=random.randint(18,60)+int(70*math.exp(-((x-1080)/240)**2)); sky+=f'<rect x="{x}" y="{hz-h}" width="{w}" height="{h}"/>'
    if h>90: sky+=f'<rect x="{x+w/2-1}" y="{hz-h-18}" width="2" height="18"/>'
    x+=w+random.choice([0,4,10])
wins=''.join(f'<rect x="{x}" y="{y}" width="4" height="5" opacity="{random.uniform(.25,.9):.2f}"/>' for x in range(1000,1255,13) for y in range(325,392,13) if random.random()<.33)
ref=''.join(f'<rect x="{1080-w/2+random.randint(-14,14)}" y="{y}" width="{w}" height="4" rx="2" opacity="{1-(y-hz)/190:.2f}"/>' for y,w in [(hz+10+i*15,230-i*13) for i in range(10)])
bars=''.join(f'<rect x="850" y="{270+i*22}" width="460" height="{4+i*1.6}" fill="black"/>' for i in range(6))
svg=f'''<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}"><defs>
<linearGradient id="s" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#1b1147"/><stop offset=".38" stop-color="#6b2a8f"/><stop offset=".7" stop-color="#e8437f"/><stop offset="1" stop-color="#ffb36b"/></linearGradient>
<linearGradient id="sea" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#b03a86"/><stop offset="1" stop-color="#1a1040"/></linearGradient>
<linearGradient id="sun" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ffe27a"/><stop offset="1" stop-color="#ff5c8f"/></linearGradient>
<linearGradient id="t" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#ffd37a"/><stop offset=".5" stop-color="#ff7fb0"/><stop offset="1" stop-color="#c79bff"/></linearGradient>
<linearGradient id="shade" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#120a30" stop-opacity=".72"/><stop offset=".6" stop-color="#120a30" stop-opacity="0"/></linearGradient>
<mask id="m"><rect width="{W}" height="{H}" fill="white"/>{bars}</mask><clipPath id="r"><rect width="{W}" height="{H}" rx="22"/></clipPath></defs>
<g clip-path="url(#r)"><rect width="{W}" height="{hz}" fill="url(#s)"/><circle cx="1080" cy="270" r="150" fill="url(#sun)" mask="url(#m)"/>
<g fill="#3a1660">{sky}</g><g fill="#ffc98a">{wins}</g><rect y="{hz}" width="{W}" height="{H-hz}" fill="url(#sea)"/><g fill="#ffb08a">{ref}</g>
<rect width="{W}" height="{H}" fill="url(#shade)"/>
<g fill="#0e0726">{palm(1440,H+10,330,-46,1.35)}{palm(1530,H+10,440,26,1.6)}{palm(1335,H+10,215,24,.95)}<path d="M1180 {H} Q1400 {H-52} {W} {H-40} V{H}Z"/></g>
<text x="90" y="262" font-family="Bahnschrift" font-weight="700" font-size="132" letter-spacing="-1" fill="url(#t)">Neon Trainer</text>
<text x="96" y="326" font-family="Segoe UI Semibold" font-size="34" fill="#fff">A clean story mode trainer for GTA VI on PC</text>
<g font-family="Segoe UI Semibold" font-size="24"><rect x="96" y="446" width="74" height="50" rx="11" fill="#fff"/><text x="133" y="479" text-anchor="middle" fill="#1a1040">F4</text><text x="188" y="479" fill="#fff">opens the menu</text>
<rect x="400" y="446" width="356" height="50" rx="25" fill="#120a30" fill-opacity=".55" stroke="#ff7fb0" stroke-width="2"/><text x="578" y="479" text-anchor="middle" fill="#fff">VODKA Native and Legacy</text></g></g></svg>'''

def page(name,body): (out/name).write_text('<meta charset="utf8"><body style="margin:0;background:transparent">'+body,encoding='utf8')
page('banner.html',svg)

DEFS="""<defs><linearGradient id="bg" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#1b1147"/><stop offset=".55" stop-color="#5b2486"/><stop offset="1" stop-color="#d93f80"/></linearGradient>
<linearGradient id="sun" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ffe27a"/><stop offset="1" stop-color="#ff5c8f"/></linearGradient>
<linearGradient id="t" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#ffd37a"/><stop offset="1" stop-color="#ff7fb0"/></linearGradient></defs>"""
def start(h): return f'<svg xmlns="http://www.w3.org/2000/svg" width="1600" height="{h}" viewBox="0 0 1600 {h}" font-family="Segoe UI Semibold" fill="#fff">{DEFS}<clipPath id="r"><rect width="1600" height="{h}" rx="22"/></clipPath><g clip-path="url(#r)"><rect width="1600" height="{h}" fill="url(#bg)"/>'
def folder(x,y,s=1,c='#ffc65c'): return f'<g transform="translate({x} {y}) scale({s})"><path d="M0 6Q0 0 6 0H20L27 8H50Q56 8 56 14V40Q56 46 50 46H6Q0 46 0 40Z" fill="{c}"/><path d="M0 17H56V40Q56 46 50 46H6Q0 46 0 40Z" fill="#fff" opacity=".22"/></g>'

# three steps
b=start(560)+f'<circle cx="1390" cy="60" r="210" fill="url(#sun)" opacity=".5"/><text x="70" y="98" font-family="Bahnschrift" font-weight="700" font-size="58" fill="url(#t)">Install in VODKA</text><text x="70" y="140" font-size="26">One folder for both renderers, Native and Legacy</text>'
for i,(h,l) in enumerate([('Open the ZIP','Inside is the folder mods'),('Drag mods into VODKA','Next to vodka-continued.exe'),('Play and press F4','Once your save has loaded')]):
    x=70+i*500
    b+=f'<rect x="{x}" y="180" width="460" height="320" rx="20" fill="#120a30" fill-opacity=".78"/><circle cx="{x+50}" cy="232" r="24" fill="url(#sun)"/><text x="{x+50}" y="242" text-anchor="middle" font-size="28" fill="#1a1040">{i+1}</text><text x="{x+90}" y="242" font-size="30">{h}</text><text x="{x+28}" y="474" font-size="24" fill="#e6d8ff">{l}</text>'
b+=folder(219,284,2.9)+'<text x="300" y="382" text-anchor="middle" font-size="34" fill="#4a2600">mods</text>'
b+='<g transform="translate(0 -12)"><rect x="636" y="320" width="370" height="46" rx="10" fill="#ff7fb0" fill-opacity=".28"/>'
b+=folder(604,282,.7)+'<text x="656" y="307" font-size="25">VODKA</text>'+folder(648,327,.7,'#ff7fb0')+'<text x="700" y="352" font-size="25">mods</text>'+folder(648,374,.7)+'<text x="700" y="399" font-size="25">native</text>'
b+='<path transform="translate(654 414)" d="M0 4Q0 0 4 0H17L26 9V28Q26 32 22 32H4Q0 32 0 28Z" fill="#c79bff"/><text x="700" y="439" font-size="25">vodka-continued.exe</text></g>'
b+='<rect x="1235" y="290" width="130" height="116" rx="20" fill="#cbb8ec"/><rect x="1235" y="282" width="130" height="110" rx="20" fill="#fff"/><text x="1300" y="354" text-anchor="middle" font-size="50" fill="#1a1040">F4</text>'
page('install.html',b+'</g></svg>')

# six panels: a title and three short lines each
P='stroke="#fff" stroke-width="5" fill="none" stroke-linecap="round" stroke-linejoin="round"'
star='M0 -24L7 -8 24 -7 11 4 15 21 0 12 -15 21 -11 4 -24 -7 -7 -8Z'
cards=[('Player',('God mode, $50,000 a press','0 to 6 stars, or no police','Bodyguards at your side'),'#e8307f','#8a2be2',''.join(f'<path transform="translate({j*46-8} 0)" d="{star}" fill="#ffd37a"/>' for j in range(6))),
('Style',('125 outfits, or random by style','232 hairstyles, 43 beards','Save your favorite looks'),'#0e8577','#1b4b8f',f'<path transform="translate(8 0)" d="M-14 -28L-40 -14 -30 6 -20 1V30H20V1L30 6 40 -14 14 -28Q0 -14 -14 -28Z" {P}/>'),
('Vehicles',("Randy's, Wyman's, Moses's cars",'Spawn any vehicle by type','Auto-drive, track and repair'),'#e2562a','#c41e66',f'<path d="M-12 20H-24V4L-8 0 8 -20H48L66 0 88 5V20H76M50 20H14" {P}/><circle cx="1" cy="20" r="12" {P}/><circle cx="63" cy="20" r="12" {P}/>'),
('Weapons',('Everything at once','By type or one by one','No reload'),'#6d3bf0','#c02a8a',f'<circle r="25" {P}/><path d="M0 -36V-14M0 14V36M-36 0H-14M14 0H36" {P}/>'),
('Teleport',('To your waypoint','Back to your last spot','To story places'),'#2b6fd0','#5b2486',f'<path d="M0 32C-22 6 -24 0 -24 -8A24 24 0 0 1 24 -8C24 0 22 6 0 32Z" {P}/><circle cy="-8" r="8" {P}/>'),
('World',('Sun, rain or a hurricane','Time of day','Slow motion'),'#d9731a','#d0256c',f'<circle r="15" {P}/><path d="M0 -36V-27M0 27V36M-36 0H-27M27 0H36M-25 -25L-19 -19M19 19L25 25M-25 25L-19 19M19 -19L25 -25" {P}/>')]
f='<svg xmlns="http://www.w3.org/2000/svg" width="1600" height="740" viewBox="0 0 1600 740" font-family="Segoe UI Semibold" fill="#fff">'
for i,(h,l,c1,c2,ic) in enumerate(cards):
    x,y=(i%3)*540,(i//3)*380
    lines=''.join(f'<text x="36" y="{236+j*40}" font-size="27">{t}</text>' for j,t in enumerate(l))
    f+=f'<linearGradient id="c{i}" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="{c1}"/><stop offset="1" stop-color="{c2}"/></linearGradient><clipPath id="k{i}"><rect width="520" height="360" rx="22"/></clipPath><g transform="translate({x} {y})" clip-path="url(#k{i})"><rect width="520" height="360" fill="url(#c{i})"/><g fill="#0e0726" opacity=".24">{palm(462,380,300,-24,1.0)}</g><g transform="translate(66 72)">{ic}</g><text x="36" y="182" font-family="Bahnschrift" font-weight="700" font-size="52">{h}</text>{lines}</g>'
page('features.html',f+'</svg>')

# what is new: three menus from scripts/preview.py
import base64
n=start(900)+'<circle cx="1330" cy="90" r="230" fill="url(#sun)" opacity=".5"/><g fill="#0e0726" opacity=".3">'+palm(1500,910,560,-50,1.9)+palm(60,910,420,36,1.5)+'</g>'
n+='<text x="70" y="108" font-family="Bahnschrift" font-weight="700" font-size="72" fill="url(#t)">New in Neon Trainer 0.1.10</text><text x="70" y="156" font-size="28">For GTA VI story mode on PC</text>'
for i,(pic,h,l) in enumerate([('guards','Bodyguards','Up to 6, they fight for you'),('drive','Auto-drive','To your waypoint, by itself'),('clothes','Your wardrobe','Keep the looks you like')]):
    x=70+i*500; data=base64.b64encode((Path(__file__).parent.parent/f'media/example-{pic}.jpg').read_bytes()).decode()
    n+=f'<clipPath id="n{i}"><rect width="460" height="650" rx="20"/></clipPath><g transform="translate({x} 200)" clip-path="url(#n{i})"><rect width="460" height="650" fill="#120a30" fill-opacity=".82"/><image width="460" height="494" href="data:image/jpeg;base64,{data}"/><text x="28" y="558" font-family="Bahnschrift" font-weight="700" font-size="42" fill="url(#t)">{h}</text><text x="28" y="604" font-size="24" fill="#e6d8ff">{l}</text></g>'
page('whatsnew.html',n+'</g></svg>')
