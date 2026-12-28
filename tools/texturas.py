# Mide paginas de textura, uso por sprite y audio (solo lectura). Uso: python -I texturas.py data.win
import struct,sys,io,collections
import numpy as np
from PIL import Image
Image.MAX_IMAGE_PIXELS=None
d=open(sys.argv[1],'rb').read(); u=lambda o:struct.unpack_from('<I',d,o)[0]; s=lambda o:struct.unpack_from('<i',d,o)[0]
T=lambda p:d[p:p+u(p-4)].decode('utf8','replace')
C={};o=8
while o<len(d): C[d[o:o+4].decode()]=(o+8,u(o+4)); o+=8+u(o+4)
L=lambda k:[u(C[k][0]+4+4*i) for i in range(u(C[k][0]))]
pag=[]
for i,e in enumerate(L('TXTR')):
    p=u(e+4) if d[u(e+4):u(e+4)+4]==b'\x89PNG' else u(e+8)
    im=np.array(Image.open(io.BytesIO(d[p:])).convert('RGBA')); pag.append(im)
    c=np.ascontiguousarray(im).view('<u4').reshape(im.shape[:2]).copy(); a=im[...,3]; c[a==0]=0
    n=len(np.unique(c)); h,w=c.shape; mx=0; mal=0
    for y in range(0,h,64):
        for x in range(0,w,64):
            k=len(np.unique(c[y:y+64,x:x+64])); mx=max(mx,k); mal+=k>256
    print(f'pagina {i}: {w}x{h} colores {n} | celda 64x64: max {mx}, celdas >256: {mal} | opaco {100*(a>0).mean():.0f}% | semitransp {100*((a>0)&(a<255)).mean():.2f}%')
print('bytes/pagina en 8 bits: 3x16 MiB = 48 MiB + paletas; DXT5 igual; RGBA 193 MiB')
g=[]
for e in L('SPRT'):
    n=u(e+56); g.append((n,T(u(e)),u(e+4),u(e+8)))
g.sort(reverse=True); print('sprites con mas cuadros',g[:8]); print('mayores',sorted(g,key=lambda x:-x[2]*x[3])[:8])
