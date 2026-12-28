# Cuanto ocuparian las paginas de textura sin perder ni un color (solo lectura). Uso: python -I memoria_tex.py data.win
import struct,sys,io
import numpy as np
from PIL import Image
Image.MAX_IMAGE_PIXELS=None
d=open(sys.argv[1],'rb').read(); u=lambda o:struct.unpack_from('<I',d,o)[0]
C={};o=8
while o<len(d): C[d[o:o+4].decode()]=(o+8,u(o+4)); o+=8+u(o+4)
L=lambda k:[u(C[k][0]+4+4*i) for i in range(u(C[k][0]))]
M=2**20
for N in (32,64):
    vac=p8=rg=0
    for e in L('TXTR'):
        p=u(e+4) if d[u(e+4):u(e+4)+4]==b'\x89PNG' else u(e+8)
        im=np.array(Image.open(io.BytesIO(d[p:])).convert('RGBA')); c=np.ascontiguousarray(im).view('<u4').reshape(im.shape[:2]).copy(); c[im[...,3]==0]=0
        for y in range(0,c.shape[0],N):
            for x in range(0,c.shape[1],N):
                k=len(np.unique(c[y:y+N,x:x+N]))
                if k==1 and c[y,x]==0: vac+=1
                elif k<=256: p8+=1
                else: rg+=1
    print(f'celda {N}: vacias {vac}, exactas en 8 bits {p8}, en color completo {rg} -> solo ocupadas {(p8*(N*N+1024)+rg*N*N*4)/M:.1f} MiB; paginas enteras 8 bits + paletas + celdas completas {(48.25*M+(vac+p8+rg)*1024+rg*N*N*4)/M:.1f} MiB')
a=set((struct.unpack_from('<HHHH',d,e)+(struct.unpack_from('<H',d,e+20)[0],)) for e in L('TPAG')); print('recortes unicos',len(a),'area RGBA MiB',sum(x[2]*x[3]*4 for x in a)/M)
