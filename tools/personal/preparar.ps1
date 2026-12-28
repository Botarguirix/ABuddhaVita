# Prepara tu copia de "Arrest of a stone Buddha" para PS Vita. No descarga ni envia nada: todo se queda en la carpeta "salida".
#  1. Busca el .exe de Steam y comprueba por SHA-256 que es la version admitida.
#  2. Hace el VPK personal: el publico, con tus imagenes si las pones en la carpeta "imagenes".
#  3. Deja la carpeta que hay que copiar a la consola.
param([string]$Exe = '')
$ErrorActionPreference = 'Stop'
$SHA = '92a1e73a8d82657a0a5c09c5ba99e430cfae67054f9a773fad91941436bd781f'; $TAM = 109810176
$NOMBRE = 'arrest of a stone buddha.exe'; $APP = '1151120'
$es = (Get-UICulture).TwoLetterISOLanguageName -eq 'es'
function T($a, $b) { if ($es) { $a } else { $b } }
function Fin($t) { Write-Host ''; Write-Host $t -ForegroundColor Red; exit 1 }

# PNG de 8 bits con paleta de 256 colores, sin transparencia: lo unico que admite el icono y la LiveArea de la Vita
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System; using System.Collections.Generic; using System.Drawing; using System.Drawing.Drawing2D; using System.Drawing.Imaging; using System.IO; using System.IO.Compression; using System.Runtime.InteropServices;
public static class Png8 {
  class Caja { public List<int> c; public int eje; public long peso; }
  static int K(int c, int e) { return (c >> (16 - 8 * e)) & 255; }
  static Caja Mide(List<int> l, Dictionary<int,int> n) { var q = new Caja { c = l }; int mejor = 0; long t = 0; foreach (int c in l) t += n[c];
    for (int e = 0; e < 3; e++) { int a = 255, b = 0; foreach (int c in l) { int v = K(c, e); if (v < a) a = v; if (v > b) b = v; } if (b - a > mejor) { mejor = b - a; q.eje = e; } }
    q.peso = l.Count > 1 ? (long)mejor * mejor * (long)Math.Sqrt(t) : 0; return q; }
  static void Trozo(Stream s, string t, byte[] d) { var b = new byte[d.Length + 4]; for (int i = 0; i < 4; i++) b[i] = (byte)t[i]; Array.Copy(d, 0, b, 4, d.Length);
    uint c = 0xffffffff; foreach (byte x in b) { c ^= x; for (int k = 0; k < 8; k++) c = (c & 1) != 0 ? 0xedb88320 ^ (c >> 1) : c >> 1; } Num(s, (uint)d.Length); s.Write(b, 0, b.Length); Num(s, ~c); }
  static void Num(Stream s, uint v) { for (int i = 24; i >= 0; i -= 8) s.WriteByte((byte)(v >> i)); }
  // recorta por el centro para llenar w x h sin deformar
  public static byte[] Hace(string ruta, int w, int h) {
    var px = new int[w * h];
    using (var o = Image.FromFile(ruta)) using (var b = new Bitmap(w, h, PixelFormat.Format32bppRgb)) {
      using (var g = Graphics.FromImage(b)) using (var at = new ImageAttributes()) { g.Clear(Color.Black); g.InterpolationMode = InterpolationMode.HighQualityBicubic; g.PixelOffsetMode = PixelOffsetMode.HighQuality; at.SetWrapMode(WrapMode.TileFlipXY);
        double k = Math.Min((double)o.Width / w, (double)o.Height / h); float an = (float)(w * k), al = (float)(h * k); g.DrawImage(o, new Rectangle(0, 0, w, h), (o.Width - an) / 2, (o.Height - al) / 2, an, al, GraphicsUnit.Pixel, at); }
      var d = b.LockBits(new Rectangle(0, 0, w, h), ImageLockMode.ReadOnly, PixelFormat.Format32bppRgb); for (int y = 0; y < h; y++) Marshal.Copy(new IntPtr(d.Scan0.ToInt64() + (long)y * d.Stride), px, y * w, w); b.UnlockBits(d); }
    var n = new Dictionary<int,int>(); for (int i = 0; i < px.Length; i++) { int c = px[i] & 0xffffff; int q; n.TryGetValue(c, out q); n[c] = q + 1; }
    var cj = new List<Caja> { Mide(new List<int>(n.Keys), n) };
    while (cj.Count < 256) { int m = 0; for (int i = 1; i < cj.Count; i++) if (cj[i].peso > cj[m].peso) m = i; if (cj[m].peso == 0) break; var l = cj[m].c; int e = cj[m].eje; l.Sort((a, z) => K(a, e).CompareTo(K(z, e)));
      long t = 0, s = 0; foreach (int c in l) t += n[c]; int p = 0; while (p < l.Count - 1 && s * 2 < t) s += n[l[p++]]; if (p < 1) p = 1; cj[m] = Mide(l.GetRange(0, p), n); cj.Add(Mide(l.GetRange(p, l.Count - p), n)); }
    var pal = new byte[768]; for (int i = 0; i < cj.Count; i++) { long t = 0; var s = new long[3]; foreach (int c in cj[i].c) { t += n[c]; for (int e = 0; e < 3; e++) s[e] += (long)K(c, e) * n[c]; } for (int e = 0; e < 3; e++) pal[i * 3 + e] = (byte)((s[e] + t / 2) / t); }
    var cerca = new Dictionary<int,byte>(); var er = new float[(w + 2) * 3]; var sg = new float[(w + 2) * 3]; var z8 = new MemoryStream(); var raw = new byte[(w + 1) * h]; var v3 = new int[3];
    for (int y = 0; y < h; y++) { Array.Clear(sg, 0, sg.Length); for (int x = 0; x < w; x++) { int c = px[y * w + x]; for (int e = 0; e < 3; e++) v3[e] = Math.Max(0, Math.Min(255, (int)Math.Round(K(c, e) + er[(x + 1) * 3 + e])));
        int key = v3[0] << 16 | v3[1] << 8 | v3[2]; byte ix; if (!cerca.TryGetValue(key, out ix)) { int mj = int.MaxValue; for (int i = 0; i < cj.Count; i++) { int a = v3[0] - pal[i*3], b = v3[1] - pal[i*3+1], g = v3[2] - pal[i*3+2], ds = a*a*2 + b*b*4 + g*g; if (ds < mj) { mj = ds; ix = (byte)i; } } cerca[key] = ix; }
        raw[y * (w + 1) + 1 + x] = ix; for (int e = 0; e < 3; e++) { float q = v3[e] - pal[ix * 3 + e]; er[(x + 2) * 3 + e] += q * 7 / 16; sg[x * 3 + e] += q * 3 / 16; sg[(x + 1) * 3 + e] += q * 5 / 16; sg[(x + 2) * 3 + e] += q / 16; } }
      var t = er; er = sg; sg = t; }
    z8.WriteByte(0x78); z8.WriteByte(0x9c); using (var df = new DeflateStream(z8, CompressionMode.Compress, true)) df.Write(raw, 0, raw.Length); uint A = 1, B = 0; foreach (byte x in raw) { A = (A + x) % 65521; B = (B + A) % 65521; } Num(z8, B << 16 | A);
    var r = new MemoryStream(); r.Write(new byte[] { 137, 80, 78, 71, 13, 10, 26, 10 }, 0, 8); var ih = new MemoryStream(); Num(ih, (uint)w); Num(ih, (uint)h); ih.Write(new byte[] { 8, 3, 0, 0, 0 }, 0, 5); Trozo(r, "IHDR", ih.ToArray()); Trozo(r, "PLTE", pal); Trozo(r, "IDAT", z8.ToArray()); Trozo(r, "IEND", new byte[0]); return r.ToArray(); }
}
'@

$aqui = Split-Path -Parent $MyInvocation.MyCommand.Path
Write-Host 'Arrest of a stone Buddha - PS Vita' -ForegroundColor Yellow
Write-Host (T 'Hace falta tu propia copia de Steam. Lo que sale aqui es para ti: no lo compartas.' 'You need your own Steam copy. The output is for you only: do not share it.')

# --- 1. la copia de Steam
if (-not $Exe) {
  $bib = @(); foreach ($k in 'HKCU:\Software\Valve\Steam', 'HKLM:\SOFTWARE\WOW6432Node\Valve\Steam') { $p = Get-ItemProperty $k -ErrorAction SilentlyContinue; if ($p.SteamPath) { $bib += $p.SteamPath }; if ($p.InstallPath) { $bib += $p.InstallPath } }
  foreach ($b in @($bib)) { $v = Join-Path $b 'steamapps\libraryfolders.vdf'; if (Test-Path -LiteralPath $v) { foreach ($m in [regex]::Matches([IO.File]::ReadAllText($v), '"path"\s+"([^"]+)"')) { $bib += $m.Groups[1].Value.Replace('\\', '\') } } }
  foreach ($b in $bib) { $acf = Join-Path $b "steamapps\appmanifest_$APP.acf"; if (Test-Path -LiteralPath $acf) { $m = [regex]::Match([IO.File]::ReadAllText($acf), '"installdir"\s+"([^"]+)"'); $c = Join-Path $b ('steamapps\common\' + $m.Groups[1].Value + '\' + $NOMBRE); if (Test-Path -LiteralPath $c) { $Exe = $c; break } } }
}
elseif (Test-Path -LiteralPath $Exe -PathType Container) { $Exe = Join-Path $Exe $NOMBRE }
if (-not $Exe -or -not (Test-Path -LiteralPath $Exe)) { Fin (T "No encuentro el juego. Arrastra `"$NOMBRE`" encima de PREPARAR.bat." "Game not found. Drop `"$NOMBRE`" onto PREPARAR.bat.") }
Write-Host (T "`n1/3 Comprobando tu copia..." "`n1/3 Checking your copy...")
if ((Get-Item -LiteralPath $Exe).Length -ne $TAM -or (Get-FileHash -LiteralPath $Exe -Algorithm SHA256).Hash.ToLower() -ne $SHA) { Fin (T "Este archivo no es el de Steam, build 5830773 (SHA-256 $SHA). Es la unica version admitida." "This file is not the Steam one, build 5830773 (SHA-256 $SHA). It is the only supported version.") }
Write-Host (T '    Correcta: Steam, build 5830773' '    Correct: Steam, build 5830773') -ForegroundColor Green

# --- 2. el VPK
Write-Host (T '2/3 Haciendo el VPK...' '2/3 Building the VPK...')
$base = Get-ChildItem -LiteralPath $aqui -Filter 'ABuddhaVita-*.vpk' | Sort-Object Name | Select-Object -Last 1
if (-not $base) { Fin (T 'Falta el VPK publico (ABuddhaVita-*.vpk) junto a este programa.' 'The public VPK (ABuddhaVita-*.vpk) is missing next to this program.') }
$sal = Join-Path $aqui 'salida'; $dat = Join-Path $sal 'ux0\data\abuddha'; New-Item -ItemType Directory -Force $dat | Out-Null
$IMG = @(@('icono', 'sce_sys/icon0.png', 128, 128), @('arranque', 'sce_sys/pic0.png', 960, 544), @('carga', 'sce_sys/carga.png', 960, 544), @('fondo', 'sce_sys/livearea/contents/bg.png', 840, 500), @('boton', 'sce_sys/livearea/contents/startup.png', 280, 158))
$mias = @{}; $lista = @()
foreach ($i in $IMG) { foreach ($x in 'png', 'jpg', 'jpeg', 'bmp') { $f = Join-Path $aqui "imagenes\$($i[0]).$x"; if (Test-Path -LiteralPath $f) { try { $mias[$i[1]] = [Png8]::Hace($f, $i[2], $i[3]) } catch { Fin (T "No puedo leer la imagen $f" "Cannot read the image $f") }; $lista += "$($i[0]).$x"; break } } }
Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
$vpk = Join-Path $sal 'ABuddhaVita-personal.vpk'; if (Test-Path -LiteralPath $vpk) { [IO.File]::Delete($vpk) }
$a = [IO.Compression.ZipFile]::OpenRead($base.FullName); $b = [IO.Compression.ZipFile]::Open($vpk, 'Create')
try { foreach ($e in $a.Entries) { $s = $b.CreateEntry($e.FullName, 'Optimal').Open(); if ($mias.ContainsKey($e.FullName)) { $s.Write($mias[$e.FullName], 0, $mias[$e.FullName].Length) } else { $o = $e.Open(); $o.CopyTo($s); $o.Dispose() }; $s.Dispose() } } finally { $b.Dispose(); $a.Dispose() }

# --- 3. los datos
Write-Host (T '3/3 Copiando el juego...' '3/3 Copying the game...')
$des = Join-Path $dat $NOMBRE; Copy-Item -LiteralPath $Exe -Destination $des -Force
if ((Get-FileHash -LiteralPath $des -Algorithm SHA256).Hash.ToLower() -ne $SHA) { Fin (T 'La copia ha salido mal. Mira si queda espacio en el disco.' 'The copy went wrong. Check the free disk space.') }

Write-Host ''; Write-Host (T "Listo. Esta en: $sal" "Done. It is in: $sal") -ForegroundColor Green
Write-Host (T "  - ABuddhaVita-personal.vpk: el motor de $($base.Name)" "  - ABuddhaVita-personal.vpk: the engine from $($base.Name)")
if ($lista) { Write-Host (T "    con tus imagenes: $($lista -join ', ')" "    with your images: $($lista -join ', ')") } else { Write-Host (T '    sin imagenes tuyas: es igual que el publico' '    without images of yours: same as the public one') }
Write-Host (T '    No lleva nada del juego ni codigo mas rapido: el rendimiento es el mismo que el del publico.' '    It has nothing from the game and no faster code: same performance as the public one.')
Write-Host (T '  - ux0\data\abuddha: copiala a la consola, a ux0:data/abuddha/' '  - ux0\data\abuddha: copy it to the console, to ux0:data/abuddha/')
Write-Host (T 'Instala el VPK con VitaShell. El primer arranque tarda unos 3 minutos.' 'Install the VPK with VitaShell. The first launch takes about 3 minutes.')
