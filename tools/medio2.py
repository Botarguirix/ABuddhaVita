# Desplazamiento por zonas entre dos capturas: medio2.py a.bmp b.bmp -> (puntos que no casan, desplazamiento en x) por bloques
import struct,sys
def bmp(p):
    d=open(p,'rb').read(); o,=struct.unpack_from('<I',d,10); w,h=struct.unpack_from('<ii',d,18); b=struct.unpack_from('<H',d,28)[0]//8; pw=(w*b+3)//4*4
    f=[d[o+pw*y:o+pw*y+w*b] for y in range(abs(h))]
    if h>0: f.reverse()
    return [[f[y][x*b:x*b+3] for x in range(w)] for y in range(abs(h))]
I,B=bmp(sys.argv[1]),bmp(sys.argv[2])
for y0 in (30,120,240,330,420,480):
    print(y0,*['%d/%+d'%min((sum(I[y][x]!=B[y][x+d] for y in range(y0,y0+40,3) for x in range(x0,x0+48)),abs(d),d)[::2] for d in range(-4,5)) for x0 in range(12,900,48)])
