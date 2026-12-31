"""tufts.py RAM_DUMP > mods/bandana/tufts.inc: cuts his tufts of hair where they pass through the band, and lists the parts outside.

A part is given as weights of the corners of the face it comes from (they add up to 255), so the file holds no model data.
The dump is the 2 MB of main memory, saved from an emulator while he wears no helmet."""
import math,re,struct,sys
from pathlib import Path
m=Path(sys.argv[1]).read_bytes(); r=lambda a,f:struct.unpack_from('<'+f,m,a&0x1FFFFF)
c=(Path(__file__).resolve().parent/'bandana.c').read_text()
ring=lambda n:[int(v) for v in re.search(n+r'\[2\]\[RING\] = \{\s*\{([^}]*)\}',c)[1].split(',') if v.strip()]
R=[(a+b)/2-2 for a,b in zip(ring('Band_top'),ring('Band_low'))]
FACES=[(0,f) for f in (1,2,4,5,7,23,26,27,41,43,44,45,46,47,48,49,50,51,52,53,54,57,62)]+[(1,9),(1,13)]
HIGH=-190  # nothing above this can hang in front of the band
q=0x800F7800; ft,fq,v=r(q+4,'III'); V=lambda i:r(v+8*i,'3h')
def clip(P,f):
    o=[]
    for i,a in enumerate(P):
        b=P[(i+1)%len(P)]; x,y=f(a[0]),f(b[0])
        if x>=0: o.append(a)
        if x*y<0: t=x/(x-y); o.append(tuple([p+(s-p)*t for p,s in zip(u,w)] for u,w in zip(a,b)))
    return o
def cross(a,b): return [a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]
at=lambda k:(math.sin(math.radians(30*k)),-math.cos(math.radians(30*k)))
out=[]
for quad,f in FACES:
    b=r((fq+0x54*f+0x50) if quad else (ft+0x44*f+0x40),'4B')
    for half in ((0,1,2),(1,3,2)) if quad else ((0,1,2),):
        T=[(list(map(float,V(b[h]))),[float(i==j) for j in range(3)]) for i,h in enumerate(half)]
        T=clip(T,lambda p:p[1]-HIGH)
        for k in range(12):
            (ax,az),(bx,bz)=at(k),at(k+1); px,pz,qx,qz=ax*R[k],az*R[k],bx*R[(k+1)%12],bz*R[(k+1)%12]
            P=clip(T,lambda p:ax*p[2]-az*p[0]); P=clip(P,lambda p:p[0]*bz-p[2]*bx) if P else P   # between the two corners
            P=clip(P,lambda p:(p[0]-px)*(qz-pz)-(p[2]-pz)*(qx-px)) if P else P                    # outside the piece of band
            for i in range(1,len(P)-1):
                A=[P[0],P[i],P[i+1]]; e=[[s-t for s,t in zip(A[j][0],A[0][0])] for j in (1,2)]
                if math.hypot(*cross(*e))/2<25: continue
                w=[]
                for _,g in A: g=[round(x*255) for x in g]; g[g.index(max(g))]+=255-sum(g); w+=g
                out.append((f,quad*(1+(half[0]==1)),k,w,A))
if __name__=='__main__':
    print('/* Made by tufts.py: face, kind (0 a triangle, 1 and 2 the halves of a quad), piece of the band, weights. */')
    for f,q2,k,w,_ in out: print('{ %d, %d, %d, { %s } },'%(f,q2,k,', '.join(map(str,w))))
    print(len(out),'parts',file=sys.stderr)
