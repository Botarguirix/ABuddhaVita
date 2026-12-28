"""Hace en dist/ lo que se adjunta a una release: el VPK publico y el zip de la herramienta del VPK personal.
Solo mete una lista cerrada de archivos y se niega si ve en el VPK algo que no espera. Uso: python -I tools/haz_publico.py"""
import hashlib, os, re, sys, zipfile
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); D = os.path.join(R, 'dist'); P = os.path.join(R, 'tools', 'personal')
v = re.search(r'VITA_VERSION "(\d\d)\.(\d)(\d)"', open(os.path.join(R, 'CMakeLists.txt'), encoding='utf8').read()); V = f'{int(v[1])}.{v[2]}.{v[3]}'
BIEN = {'eboot.bin', 'sce_sys/param.sfo', 'sce_sys/icon0.png', 'sce_sys/pic0.png', 'sce_sys/carga.png'} | {'sce_sys/livearea/contents/' + x for x in ('bg.png', 'startup.png', 'template.xml')}
origen = os.path.join(R, 'build', 'final', 'musgo.vpk'); z = zipfile.ZipFile(origen); hay = set(z.namelist())
if hay != BIEN: sys.exit(f'El VPK no lleva lo esperado: {sorted(hay ^ BIEN)}')
e = z.read('eboot.bin')
for malo in (b'Users\\', b'/Users/', b'/home/', b'@gmail', b'@hotmail'):
    if malo in e: sys.exit(f'Dato privado en el eboot: {malo}')
os.makedirs(D, exist_ok=True); b = open(origen, 'rb').read(); n = f'ABuddhaVita-{V}.vpk'; open(os.path.join(D, n), 'wb').write(b)
c = f'ABuddhaVita-{V}-VPK-personal'; h = os.path.join(D, c + '.zip')
with zipfile.ZipFile(h, 'w', zipfile.ZIP_DEFLATED) as o:
    for f in ('PREPARAR.bat', 'preparar.ps1', 'LEEME.txt', 'imagenes/LEEME.txt'):
        t = open(os.path.join(P, f), 'rb').read().replace(b'\r\n', b'\n').replace(b'\n', b'\r\n'); o.writestr(f'{c}/{f}', t)
    o.writestr(f'{c}/{n}', b)
for f in (n, c + '.zip'):
    q = open(os.path.join(D, f), 'rb').read(); print(f, len(q), hashlib.sha256(q).hexdigest())
