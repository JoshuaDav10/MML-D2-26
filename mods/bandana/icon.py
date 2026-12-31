"""icon.py [PICTURE.png]: draws the bandana's 32 x 32 picture for the Special Items page and writes mods/bandana/icon.inc.
The mod has no room in the game's own pictures, so the icon is a list of one-pixel-high bars: x, y, length, color."""
import math,os,subprocess as sp,sys
HERE=os.path.dirname(os.path.abspath(__file__)); K=8
EDGE,DARK,RED,LIGHT,DEEP=1,2,3,4,5
COLORS={EDGE:(0x30,0x08,0x08),DARK:(0x70,0x10,0x10),RED:(0xD8,0x20,0x1C),LIGHT:(0xF8,0x68,0x58),DEEP:(0xA0,0x18,0x14)}
big=[[0]*(32*K) for _ in range(32*K)]
def fill(pts,color):
    """A filled shape, row by row."""
    for y in range(32*K):
        h=y+.5; cuts=sorted(a+(h-b)*(u-a)/(v-b) for (a,b),(u,v) in zip(pts,pts[1:]+pts[:1]) if (b<=h)!=(v<=h))
        for a,b in zip(cuts[::2],cuts[1::2]):
            for x in range(max(0,math.ceil(a-.5)),min(32*K,math.ceil(b-.5))): big[y][x]=color
def line(pts,color,wide):
    for (x,y),(u,v) in zip(pts,pts[1:]):
        l=math.hypot(u-x,v-y) or 1; a,b=-(v-y)/l*wide/2,(u-x)/l*wide/2; fill([(x+a,y+b),(u+a,v+b),(u-a,v-b),(x-a,y-b)],color)
def oval(x,y,u,v,color): fill(arc(0,360,(x+u)/2,(y+v)/2,(u-x)/2,(v-y)/2),color)
def arc(a,b,cx,cy,rx,ry,n=40): return [((cx+rx*math.cos(math.radians(a+(b-a)*i/n)))*K,(cy+ry*math.sin(math.radians(a+(b-a)*i/n)))*K) for i in range(n+1)]
def strip(pts,wide,color,light=None):
    """A tail: a line of points that gets wider toward its end."""
    n=len(pts)
    for i in range(n-1):
        (x,y),(u,v)=pts[i],pts[i+1]; l=math.hypot(u-x,v-y); nx,ny=-(v-y)/l,(u-x)/l; a,b=wide[0]+(wide[1]-wide[0])*i/(n-1),wide[0]+(wide[1]-wide[0])*(i+1)/(n-1)
        fill([((x+nx*a)*K,(y+ny*a)*K),((u+nx*b)*K,(v+ny*b)*K),((u-nx*b)*K,(v-ny*b)*K),((x-nx*a)*K,(y-ny*a)*K)],color)
        if light: line([((x+nx*a*.4)*K,(y+ny*a*.4)*K),((u+nx*b*.4)*K,(v+ny*b*.4)*K)],light,K)
def curve(p,n=14):
    q=lambda t,i:(1-t)**3*p[0][i]+3*(1-t)**2*t*p[1][i]+3*(1-t)*t*t*p[2][i]+t**3*p[3][i]
    return [(q(i/n,0),q(i/n,1)) for i in range(n+1)]
C=(12.5,10); R=(9.5,4.2); H=6.5
fill(arc(180,360,*C,*R)+[(x,y+H*K) for x,y in reversed(arc(180,360,*C,*R))],DARK)                      # the far side, seen from inside
strip(curve([(23,15),(27,17),(24.5,23),(28,28)]),(1.6,2.6),DEEP)                                                    # tail behind
strip(curve([(22.5,15.5),(21,20),(24,24),(18.5,29)]),(1.6,2.8),RED,LIGHT)                                             # tail in front
fill(arc(180,0,*C,*R)+[(x,y+H*K) for x,y in reversed(arc(180,0,*C,*R))],RED)                            # the near side
line([(x,y+1.6*K) for x,y in arc(165,40,*C,*R)],LIGHT,1.2*K)
line([(x,y+(H-.6)*K) for x,y in arc(180,0,*C,*R)],DEEP,1.2*K)
oval(20,10.5,26,17.5,RED); oval(21.5,11.5,24,13.5,LIGHT)                      # knot
small=[[0]*32 for _ in range(32)]
for y in range(32):
    for x in range(32):
        n={}
        for r in big[y*K:y*K+K]:
            for v in r[x*K:x*K+K]: n[v]=n.get(v,0)+1
        small[y][x]=max(n,key=n.get)
out=[r[:] for r in small]
for y in range(32):
    for x in range(32):
        if not small[y][x] and any(0<=x+a<32 and 0<=y+b<32 and small[y+b][x+a] for a,b in ((1,0),(-1,0),(0,1),(0,-1))): out[y][x]=EDGE
bars=[]
for y in range(32):
    x=0
    while x<32:
        e=x
        while e<32 and out[y][e]==out[y][x]: e+=1
        if out[y][x]: bars.append((x,y,e-x,out[y][x]-1))
        x=e
open(HERE+'/icon.inc','w').write(''.join('{ %d, %d, %d, %d },\n'%b for b in bars)); print(len(bars),'bars')
if len(sys.argv)>1:
    raw=b''.join(bytes(COLORS.get(v,(0x60,0x58,0x60))) for r in out for v in r)
    sp.run(['ffmpeg','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','32x32','-i','-','-vf','scale=512:512:flags=neighbor','-frames:v','1',sys.argv[1]],input=raw,check=True)
