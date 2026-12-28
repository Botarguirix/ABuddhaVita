"""cuenta.py registro...: resume las medidas de la Vita (imagenes perdidas, velocidad, sonido, memoria, nucleos)"""
import re,sys
for f in sys.argv[1:]:
    t=open(f,encoding='utf8',errors='replace').read(); F=re.findall(r'([\d.]+) pasos/s, peor ([\d.]+) ms, (\d+) de mas.*?; (\d+) imagenes',t)[1:]
    N=[[int(x) for x in re.findall(r'\d:(\d+)%',l)] for l in t.splitlines() if '[nucleos]' in l]; N=[x for x in N if len(x)==4]; S=[(float(a),float(b)) for a,b in re.findall(r'sonido ([\d.]+) ms.*?peor ([\d.]+)',t)]
    I=[int(x) for x in re.findall(r', (\d+) instancias, logica',t)]; T=[float(a)+float(b) for a,b in re.findall(r'logica ([\d.]+) \+ dibujo ([\d.]+)',t)]
    print(f.split('/')[-1],len(F)*300,'pasos; pasos/s min',min(float(x[0]) for x in F),'media %.2f'%(sum(float(x[0]) for x in F)/len(F)),'; peor',max(float(x[1]) for x in F),'ms; perdidas',sum(int(x[3]) for x in F),'de',len(F)*600)
    print('  trabajo por paso max %.1f ms; instancias max %d; nucleos media %s max %s'%(max(T[1:]),max(I),[round(sum(c)/len(c)) for c in zip(*N)],[max(c) for c in zip(*N)]))
    if S: print('  sonido media max %.2f, picos %s; VRAM %s; monton %s; avisos %d'%(max(s[0] for s in S),sorted((s[1] for s in S),reverse=True)[:4],max(re.findall(r'VRAM (\d+) de',t),key=int),max(re.findall(r'monton (\d+)',t),key=int),len(re.findall(r'(?i)error en|\[aviso\]|excepcion',t))),'; ultima sala',re.findall(r'\[sala\] \d+ (\w+)',t)[-1])
