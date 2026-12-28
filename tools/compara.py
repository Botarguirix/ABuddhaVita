"""compara.py A B: compara las capturas de dos pruebas (work/pruebas/A y B), sin contar la zona del cartel de logro"""
import glob,os,sys,numpy as np
def L(f):
    d=open(f,'rb').read(); o=int.from_bytes(d[10:14],'little'); w=int.from_bytes(d[18:22],'little'); b=d[28]//8; s=(w*b+3)//4*4; h=(len(d)-o)//s
    return np.frombuffer(d,np.uint8,offset=o)[:s*h].reshape(h,s)[:,:w*b].reshape(h,w,b)[...,:3].astype(int)[::-1]
a,b=sys.argv[1:3]; n=m=0
for f in sorted(glob.glob(f'work/pruebas/{a}/c.bmp_*.bmp')):
    g=f'work/pruebas/{b}/'+os.path.basename(f)
    if not os.path.exists(g): print('falta',g); continue
    x=np.abs(L(f)-L(g)).max(2); x[:92,278:682]=0; n+=1
    if x.any(): m+=1; ys,xs=np.nonzero(x); (m<=12) and print(os.path.basename(f),len(ys),'puntos, max',x.max(),'x',xs.min(),xs.max(),'y',ys.min(),ys.max())
print(a,b,n,'imagenes,',m,'distintas')
