# Comprueba la imagen intermedia: cuanto se ha movido cada franja de la pantalla entre anterior, intermedia y nueva
import sys,struct
def bmp(p):
    d=open(p,'rb').read(); o,=struct.unpack_from('<I',d,10); w,h=struct.unpack_from('<ii',d,18); b=struct.unpack_from('<H',d,28)[0]//8; pw=(w*b+3)//4*4; H=abs(h)
    f=[d[o+pw*y:o+pw*y+w*b] for y in range(H)]
    if h>0: f.reverse()
    return [[f[y][x*b:x*b+3] for x in range(0,w)] for y in range(3,H-2,3)]
A,I,B=[bmp(p) for p in sys.argv[1:4]]
def mueve(a,b,y0,y1,x0,x1):
    r=[]
    for d in range(-12,13):
        n=sum(a[y][x]!=b[y][x+d] for y in range(y0,y1,2) for x in range(x0,x1,2)); r.append((n,abs(d),d))
    return min(r)
H=len(A); print('alto',H,'ancho',len(A[0]))
for n,z in (('fondo',(20,100,60,900)),('zona del personaje',(140,176,390,600))): print(n,'ant->media',mueve(A,I,*z),'media->nueva',mueve(I,B,*z),'ant->nueva',mueve(A,B,*z))
