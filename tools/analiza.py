# Resumen de un data.win de GameMaker (solo lectura) para la viabilidad. Uso: python -I analiza.py data.win
import struct, sys, collections
d = open(sys.argv[1], 'rb').read()
u = lambda o: struct.unpack_from('<I', d, o)[0]
s = lambda o: struct.unpack_from('<i', d, o)[0]
T = lambda p: d[p:p + u(p - 4)].decode('utf8', 'replace') if 4 < p < len(d) else '?'
C = {}; o = 8
while o < len(d):
    k = d[o:o + 4].decode('latin1'); C[k] = (o + 8, u(o + 4)); o += 8 + u(o + 4)
print('secciones', {k: v[1] for k, v in C.items()})
g = C['GEN8'][0]
print('bytecode', d[g + 1], 'nombre', T(u(g + 4)), T(u(g + 8)))
print('GEN8 version', [u(g + 44 + 4 * i) for i in range(4)], 'ventana', u(g + 60), u(g + 64))
def L(k):
    if k not in C or C[k][1] < 4: return []
    b = C[k][0]; return [u(b + 4 + 4 * i) for i in range(u(b))]
for k in ('SPRT', 'BGND', 'OBJT', 'ROOM', 'CODE', 'SCPT', 'FONT', 'SOND', 'SHDR', 'PATH', 'TMLN', 'AUDO', 'TPAG', 'TXTR'):
    print(k, len(L(k)), end=' · ')
print()
tot = 0
for i, e in enumerate(L('TXTR')):
    for q in (e + 4, e + 8, e + 24):
        p = u(q) if q + 4 <= len(d) else 0
        if d[p:p + 8] == b'\x89PNG\r\n\x1a\n':
            w, h = struct.unpack('>II', d[p + 16:p + 24]); tot += w * h * 4; print('tex', i, w, h); break
    else: print('tex', i, '?', d[u(e + 4):u(e + 4) + 8])
print('texturas RGBA MiB', tot / 2**20)
if 'CODE' in C and C['CODE'][1] > 4:
    l = sorted(((u(e + 4), T(u(e))) for e in L('CODE')), reverse=True)
    print('codigo bytes', sum(x[0] for x in l), 'mayores', l[:12])
print('salas:')
for e in L('ROOM'):
    print('  ', T(u(e)), 'tam', u(e + 8), u(e + 12), 'speed', u(e + 16))
if 'FUNC' in C and C['FUNC'][1] > 4:
    b = C['FUNC'][0]
    F = [(T(u(b + 4 + 12 * i)), s(b + 8 + 12 * i)) for i in range(u(b))] if d[g + 1] >= 15 else [(T(u(b + 12 * i)), s(b + 4 + 12 * i)) for i in range(C['FUNC'][1] // 12)]
    print('funciones', len(F)); print(' '.join(f'{n}:{c}' for n, c in sorted(F)))
print('scripts', ' '.join(T(u(e)) for e in L('SCPT')))
print('objetos', ' '.join(T(u(e)) for e in L('OBJT')))
print('shaders', [T(u(e)) for e in L('SHDR')], 'fuentes', [T(u(e)) for e in L('FONT')])
