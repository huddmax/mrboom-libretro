import math,random,sys
W,H=1920,1200; out=sys.argv[1]
FONT="'Arial Rounded MT Bold','Arial Black',sans-serif"
def shade(c,f):
    r,g,b=[int(c[i:i+2],16) for i in(1,3,5)]
    q=(lambda v:int(v+(255-v)*f)) if f>0 else (lambda v:int(v*(1+f)))
    return '#%02x%02x%02x'%(q(r),q(g),q(b))
def pop(cx,cy,s,body,scarf,look=(0,0),bow=False,feet=True,arm=0,mouth='smile'):
    """original popcorn hero"""
    lobes=[(-62,-38,50),(0,-72,56),(62,-36,50),(74,26,42),(-74,24,42),(-34,54,46),(36,56,46),(0,0,74)]
    ol='#2b1645'; g=f'<g transform="translate({cx} {cy}) scale({s})">'
    if feet:
        for x in(-34,34): g+=f'<path d="M{x} 88 v26" stroke="{ol}" stroke-width="17" stroke-linecap="round"/><ellipse cx="{x+(8 if x>0 else -8)}" cy="122" rx="29" ry="16" fill="{scarf}" stroke="{ol}" stroke-width="8"/>'
        g+=f'<path d="M-100 30 q-42 {20-arm} -50 {-20-arm}" fill="none" stroke="{ol}" stroke-width="17" stroke-linecap="round"/><circle cx="-150" cy="{6-arm}" r="19" fill="{body}" stroke="{ol}" stroke-width="8"/>'
        g+=f'<path d="M100 30 q42 {10-arm} 50 {-40-arm}" fill="none" stroke="{ol}" stroke-width="17" stroke-linecap="round"/><circle cx="150" cy="{-14-arm}" r="19" fill="{body}" stroke="{ol}" stroke-width="8"/>'
    g+=''.join(f'<circle cx="{x}" cy="{y}" r="{r+9}" fill="{ol}"/>' for x,y,r in lobes)
    g+=''.join(f'<circle cx="{x}" cy="{y}" r="{r}" fill="{shade(body,-.17)}"/><circle cx="{x-r*.1}" cy="{y-r*.13}" r="{r*.86}" fill="{body}"/><ellipse cx="{x-r*.33}" cy="{y-r*.48}" rx="{r*.3}" ry="{r*.17}" fill="#fff" opacity=".65" transform="rotate(-28 {x-r*.33} {y-r*.48})"/>' for x,y,r in lobes)
    g+=f'<path d="M-46 -112 q18 -34 46 -14 q30 -22 44 12 q-44 -18 -90 2z" fill="#ffc83d" stroke="{ol}" stroke-width="7" stroke-linejoin="round"/>'
    lx,ly=look
    for x in(-30,30): g+=f'<ellipse cx="{x}" cy="-14" rx="24" ry="29" fill="#fff" stroke="{ol}" stroke-width="7"/><circle cx="{x+lx}" cy="{-10+ly}" r="13" fill="{ol}"/><circle cx="{x+lx+5}" cy="{-16+ly}" r="5" fill="#fff"/>'
    if mouth=='open': g+=f'<path d="M-28 28 q28 14 56 0 q-4 42 -28 42 q-24 0 -28 -42z" fill="#8d1f3f" stroke="{ol}" stroke-width="7" stroke-linejoin="round"/><path d="M-13 58 q13 -12 26 0 q-13 14 -26 0z" fill="#ff7a8a"/>'
    else: g+=f'<path d="M-24 30 q24 24 48 0" fill="none" stroke="{ol}" stroke-width="8" stroke-linecap="round"/>'
    for x in(-62,62): g+=f'<ellipse cx="{x}" cy="24" rx="14" ry="9" fill="#ff8f9c" opacity=".75"/>'
    if feet: g+=f'<path d="M-82 78 q82 38 164 0 l6 24 q-88 40 -176 0z" fill="{scarf}" stroke="{ol}" stroke-width="8" stroke-linejoin="round"/><path d="M54 100 l34 46 l-44 -8 z" fill="{shade(scarf,-.2)}" stroke="{ol}" stroke-width="8" stroke-linejoin="round"/>'
    if bow: g+=f'<g transform="translate(66 -98) rotate(22)"><path d="M0 0 l-42 -26 v52z M0 0 l42 -26 v52z" fill="{scarf}" stroke="{ol}" stroke-width="8" stroke-linejoin="round"/><circle r="13" fill="{shade(scarf,.35)}" stroke="{ol}" stroke-width="7"/></g>'
    return g+'</g>'
def firework(cx,cy,r,c,n=18):
    g=f'<circle cx="{cx}" cy="{cy}" r="{r*1.5}" fill="{c}" opacity=".10"/><circle cx="{cx}" cy="{cy}" r="{r*.8}" fill="{c}" opacity=".12"/>'
    for i in range(n):
        a=2*math.pi*i/n; q=r*(1 if i%2 else .72); x,y=math.cos(a),math.sin(a)
        g+=f'<line x1="{cx+x*r*.25}" y1="{cy+y*r*.25}" x2="{cx+x*q}" y2="{cy+y*q}" stroke="{c}" stroke-width="{r*.045}" stroke-linecap="round"/><circle cx="{cx+x*q*1.1}" cy="{cy+y*q*1.1}" r="{r*.045}" fill="#fff"/>'
    return g
def sky(rnd,dim=1):
    g='<defs><linearGradient id="sky" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#160f3d"/><stop offset=".5" stop-color="#43246f"/><stop offset=".8" stop-color="#b13d79"/><stop offset="1" stop-color="#ff9259"/></linearGradient><linearGradient id="ttl" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#fff6cf"/><stop offset=".5" stop-color="#ffd04a"/><stop offset="1" stop-color="#ff7a3c"/></linearGradient><linearGradient id="card" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#fffdf2"/><stop offset="1" stop-color="#f8e2b8"/></linearGradient></defs>'
    g+=f'<rect width="{W}" height="{H}" fill="url(#sky)"/>'
    for _ in range(150):
        x,y=rnd.random()*W,rnd.random()**1.5*820; g+=f'<circle cx="{x:.0f}" cy="{y:.0f}" r="{rnd.choice([1.5,2,2.5,4])}" fill="#fff" opacity="{rnd.uniform(.35,.95):.2f}"/>'
    return g
def wheel(cx,cy,r):
    g=f'<g stroke="#2a1650" fill="none" stroke-width="12"><path d="M{cx} {cy} L{cx-r*.55} {cy+r*1.5} M{cx} {cy} L{cx+r*.55} {cy+r*1.5}" stroke-width="20"/><circle cx="{cx}" cy="{cy}" r="{r}"/><circle cx="{cx}" cy="{cy}" r="{r*.8}" stroke-width="6"/>'
    for i in range(6): a=math.pi*i/6; g+=f'<path d="M{cx-math.cos(a)*r} {cy-math.sin(a)*r} L{cx+math.cos(a)*r} {cy+math.sin(a)*r}" stroke-width="6"/>'
    g+='</g>'
    for i in range(12):
        a=2*math.pi*i/12; x,y=cx+math.cos(a)*r,cy+math.sin(a)*r; c=['#ffd04a','#4fd6c4','#ff6f91'][i%3]
        g+=f'<path d="M{x-22} {y} h44 l-7 32 h-30z" fill="{c}" stroke="#2a1650" stroke-width="6" stroke-linejoin="round"/><circle cx="{x}" cy="{y-4}" r="7" fill="#fff3b0"/>'
    return g
def tent(x,y,w,h,a,b):
    n=6; g=''
    for i in range(n):
        x0,x1=x-w/2+w*i/n,x-w/2+w*(i+1)/n; g+=f'<path d="M{x} {y-h} L{x0} {y-h*.45} L{x0} {y} L{x1} {y} L{x1} {y-h*.45}z" fill="{a if i%2 else b}"/>'
    return g+f'<path d="M{x} {y-h} L{x-w/2} {y-h*.45} V{y} H{x+w/2} V{y-h*.45}z" fill="none" stroke="#2a1650" stroke-width="10" stroke-linejoin="round"/><path d="M{x} {y-h} v-50 l46 18 l-46 18" fill="#ffd04a" stroke="#2a1650" stroke-width="8" stroke-linejoin="round"/>'
def title(x,y,s,rot=0):
    g=f'<g transform="translate({x} {y}) rotate({rot}) scale({s})" font-family="{FONT}" font-weight="900" text-anchor="middle">'
    ls=[('M',-560,14,-7,230),('R',-385,-6,5,230),('B',-150,8,-5,290),('O',60,-12,6,290),('O',275,8,-6,290),('M',520,-4,6,290)]
    for t,lx,ly,r,fs in ls: g+=f'<text transform="translate({lx} {ly+16}) rotate({r})" font-size="{fs}" fill="#2b1645" stroke="#2b1645" stroke-width="54" stroke-linejoin="round">{t}</text>'
    for t,lx,ly,r,fs in ls: g+=f'<text transform="translate({lx} {ly}) rotate({r})" font-size="{fs}" fill="#fff" stroke="#fff" stroke-width="26" stroke-linejoin="round">{t}</text>'
    for t,lx,ly,r,fs in ls: g+=f'<text transform="translate({lx} {ly}) rotate({r})" font-size="{fs}" fill="url(#ttl)" stroke="#d9432f" stroke-width="7" stroke-linejoin="round" paint-order="stroke">{t}</text>'
    return g+'</g>'
def svg(b): return f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}">{b}</svg>'
P=[('#fff6df','#7a5cff'),('#fff6df','#ff6fae'),('#ff6b5a','#ffd04a'),('#ff8a7a','#fff6df'),('#4d9dff','#ffd04a'),('#7bbcff','#ff6fae'),('#4fcf6d','#ffd04a'),('#8be08a','#ff6fae')]
# --- title screen
r=random.Random(7); b=sky(r)
b+=firework(250,470,150,'#4fd6c4')+firework(1660,440,175,'#ff8fb3',22)+firework(1230,600,95,'#ffd04a',14)+firework(620,585,80,'#b79bff',14)
b+=wheel(1560,790,215)+tent(330,1000,360,330,'#fff1d6','#e8486a')+tent(720,1010,230,210,'#fff1d6','#2fae9f')
b+='<path d="M0 960 Q480 860 960 950 T1920 930 V1200 H0z" fill="#3a1d63"/><path d="M0 1050 Q500 960 1000 1040 T1920 1020 V1200 H0z" fill="#27124a"/>'
b+=pop(960,820,1.65,*P[0],look=(2,2),arm=70,mouth='open')
b+=pop(500,960,.92,*P[2],look=(7,-3),arm=30)+pop(1420,955,.92,*P[4],look=(-7,-3),arm=30)
b+=pop(210,1030,.72,*P[7],look=(7,-4),bow=True,arm=10,mouth='open')+pop(1715,1030,.72,*P[1],look=(-7,-4),bow=True,arm=10,mouth='open')
for _ in range(110):
    x,y=r.random()*W,r.random()*H*.85; b+=f'<rect x="{x:.0f}" y="{y:.0f}" width="{r.choice([10,14,18])}" height="8" rx="2" fill="{r.choice(["#ffd04a","#4fd6c4","#ff6f91","#b79bff","#fff"])}" transform="rotate({r.randrange(180)} {x:.0f} {y:.0f})" opacity=".85"/>'
b+=title(960,330,1.12,-2)
open(out+'/title.svg','w').write(svg(b))
# --- players screen: cards must match the text areas of the game (6x of 320x200)
r=random.Random(11); b=sky(r)+wheel(1690,330,170)+firework(210,190,120,'#4fd6c4')+firework(1370,150,80,'#ffd04a',14)
b+='<path d="M0 700 Q480 600 960 690 T1920 660 V1200 H0z" fill="#3a1d63"/><path d="M0 930 Q500 850 1000 920 T1920 900 V1200 H0z" fill="#27124a"/><rect y="1138" width="1920" height="62" fill="#160b30" opacity=".75"/>'
b+=title(800,185,.62,-2)
for i in range(8):
    cx=[11,92,172,252][i%4]*6; cy=[70,142][i//4]*6; w,h=49*6+6,37*6; body,sc=P[i]
    b+=pop(cx+w/2,cy-34,.62,body,sc,look=(0,5),bow=bool(i%2),feet=False)
    b+=f'<rect x="{cx-8}" y="{cy+6}" width="{w+16}" height="{h+10}" rx="24" fill="#140a2b" opacity=".5"/><rect x="{cx-10}" y="{cy-8}" width="{w+20}" height="{h+12}" rx="24" fill="url(#card)" stroke="{sc if body=="#fff6df" else body}" stroke-width="12"/>'
    for hx in(cx+48,cx+w-48): b+=f'<ellipse cx="{hx}" cy="{cy-8}" rx="22" ry="18" fill="{body}" stroke="#2b1645" stroke-width="6"/>'
open(out+'/players.svg','w').write(svg(b))
