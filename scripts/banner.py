# original art: sunset, sun, sea, skyline, palms
import math,random,sys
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
wins=''.join(f'<rect x="{random.randint(700,1500)}" y="{hz-random.randint(8,85)}" width="3" height="3" opacity="{random.uniform(.3,.8):.2f}"/>' for _ in range(0))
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
<g fill="#3a1660">{sky}</g><rect y="{hz}" width="{W}" height="{H-hz}" fill="url(#sea)"/><g fill="#ffb08a">{ref}</g>
<rect width="{W}" height="{H}" fill="url(#shade)"/>
<g fill="#0e0726">{palm(1440,H+10,330,-46,1.35)}{palm(1530,H+10,440,26,1.6)}{palm(1335,H+10,215,24,.95)}<path d="M1180 {H} Q1400 {H-52} {W} {H-40} V{H}Z"/></g>
<text x="90" y="262" font-family="Bahnschrift" font-weight="700" font-size="132" letter-spacing="-1" fill="url(#t)">Neon Trainer</text>
<text x="96" y="326" font-family="Segoe UI Semibold" font-size="34" fill="#fff">A clean story mode trainer for GTA VI on PC</text>
<g font-family="Segoe UI Semibold" font-size="24"><rect x="96" y="438" width="74" height="50" rx="11" fill="#fff"/><text x="133" y="471" text-anchor="middle" fill="#1a1040">F4</text><text x="188" y="471" fill="#fff">opens the menu</text></g></g></svg>'''
open(sys.argv[1],'w',encoding='utf8').write('<body style="margin:0;background:transparent">'+svg)
