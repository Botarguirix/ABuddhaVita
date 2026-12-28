"""Icono y LiveArea a partir de las imagenes del usuario (vita/arte). Salen en 8 bits con paleta de 256, como exige la Vita (si no, 0x8010113D)."""
import os
from PIL import Image
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','vita'); A=lambda n: Image.open(os.path.join(R,'arte',n))
def guarda(im,nombre,tam):
    assert im.size==tam,(nombre,im.size); q=im.convert('RGB').quantize(256,method=Image.Quantize.MEDIANCUT,kmeans=4,dither=Image.Dither.FLOYDSTEINBERG)
    p=q.getpalette() or []; q.putpalette((p+[0]*768)[:768]); f=os.path.join(R,'sce_sys',nombre); q.save(f,optimize=False,bits=8); print(nombre,q.size,q.mode,os.path.getsize(f))
guarda(A('icono.png'),'icon0.png',(128,128))
guarda(A('arranque.png'),'pic0.png',(960,544))
guarda(A('fondo.png'),'carga.png',(960,544))      # la pone el motor mientras prepara y lee los datos
# LiveArea sin titulo: el titulo va en el boton. En la consola el boton ocupa x 280-560, y 136-303 del fondo, y los accesos de arriba tapan hasta y 65
p=A('puerta.png').convert('RGB'); guarda(p.resize((882,500),Image.LANCZOS).crop((42,0,882,500)),'livearea/contents/bg.png',(840,500))
b=p.crop((60,150,620,466)).resize((280,158),Image.LANCZOS).point(lambda v:int(v*.45)).convert('RGBA')   # el rotulo «Iniciar» tapa los 30 puntos de abajo
l=A('logotipo.png').convert('RGBA'); l=l.resize((252,round(252*l.height/l.width)),Image.LANCZOS); b.alpha_composite(l,(14,34)); guarda(b,'livearea/contents/startup.png',(280,158))
