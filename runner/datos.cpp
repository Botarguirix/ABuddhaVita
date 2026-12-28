#include "datos.h"
#include "pngmini.h"
#include <csetjmp>
#include <algorithm>
static uint32_t le(FILE* f){ uint32_t v=0; if(fread(&v,1,4,f)!=4) return 0; return v; }
bool Datos::abrir(const std::string& r,std::string& err){
    ruta=r; FILE* f=fopen(r.c_str(),"rb"); if(!f){ err="no encuentro "+r; return false; }
    char m[5]={}; if(fread(m,1,4,f)!=4||strcmp(m,"FORM")){ fclose(f); err="no es un data.win"; return false; }
    uint32_t fin=le(f)+8,p=8,tope=0; while(p<fin){ fseek(f,p,SEEK_SET); if(fread(m,1,4,f)!=4) break; uint32_t n=le(f); C[m]={p+8,n}; if(!strcmp(m,"TXTR")) tope=p; p+=8+n; }
    for(auto k:{"GEN8","CODE","VARI","FUNC","STRG","TXTR","ROOM","OBJT","SPRT","SCPT","GLOB","BGND"}) if(!C.count(k)){ fclose(f); err=std::string("falta la seccion ")+k; return false; }
    // Texturas y sonidos se quedan en el archivo: solo se cargan ~33 MB
    d.resize(tope); fseek(f,0,SEEK_SET); if(fread(d.data(),1,tope,f)!=tope){ fclose(f); err="lectura incompleta"; return false; }
    if(d[C["GEN8"].first+1]!=16){ fclose(f); err="solo se admite bytecode 16 (GameMaker Studio 1.4)"; return false; }
    uint32_t b=C["TXTR"].first; fseek(f,b,SEEK_SET); uint32_t n=le(f); std::vector<uint32_t> q(n); for(auto& x:q) x=le(f);
    for(uint32_t x:q){ fseek(f,x+4,SEEK_SET); uint32_t z=le(f); uint8_t h[24]; fseek(f,z,SEEK_SET); if(fread(h,1,24,f)!=24||!png::firma(h)){ fclose(f); err="pagina de dibujos no valida"; return false; } auto be=[&](int i){ return (uint32_t)h[i]<<24|h[i+1]<<16|h[i+2]<<8|h[i+3]; }; tex.push_back({z,0,be(16),be(20)}); }
    for(size_t i=0;i<tex.size();i++) tex[i].largo=(i+1<tex.size()?tex[i+1].pos:b+C["TXTR"].second)-tex[i].pos;
    fclose(f);
    for(uint32_t e:lista(C["SPRT"].first)){ SpriteD z; z.n=txt(u(e)); z.w=s(e+4); z.h=s(e+8); z.ml=s(e+12); z.mr=s(e+16); z.mb=s(e+20); z.mt=s(e+24); z.ox=s(e+48); z.oy=s(e+52); z.vel=1; z.tipoVel=1; /* 1.4: un cuadro por paso */ z.cuadros=lista(e+56); uint32_t q=e+60+4*u(e+56); z.sep=s(e+44); z.nmasc=u(q); z.masc=q+4; spr.push_back(z); }
    for(uint32_t e:lista(C["OBJT"].first)){ ObjetoD o; o.n=txt(u(e)); o.spr=s(e+4); o.vis=s(e+8); o.sol=s(e+12); o.prof=s(e+16); o.pers=s(e+20); o.padre=s(e+24); o.mask=s(e+28); int nv=s(e+64); uint32_t l=e+80+nv*8; int t=0;
        // vertices de fisica (nv), rozamiento, despierto y cinematico van antes de la lista de eventos
        for(uint32_t g:lista(l)){ for(uint32_t v:lista(g)) { auto a=lista(v+4); if(!a.empty()) o.ev.push_back({t,s(v),s(a[0]+32)}); } t++; } obj.push_back(o); }
    salaPos=lista(C["ROOM"].first); for(uint32_t e:salaPos) salaN.push_back(txt(u(e)));
    for(uint32_t e:lista(C["CODE"].first)) cod.push_back({txt(u(e)),e+12+s(e+12),u(e+4),u(e+16)});
    for(uint32_t e:lista(C["SCPT"].first)){ uint32_t c=u(e+4); scr.push_back({txt(u(e)),c==0xffffffffu?-1:(int)(c&0x7fffffff),c!=0xffffffffu&&(c>>31)}); }
    for(uint32_t e:lista(C["GLOB"].first)) glob.push_back((int)e);
    for(uint32_t e:lista(C["SOND"].first)) son.push_back(txt(u(e)));
    for(uint32_t e:lista(C["SHDR"].first)) sha.push_back(txt(u(e)));
    for(uint32_t e:lista(C["FONT"].first)) fue.push_back(txt(u(e)));
    // Referencias de variables y funciones: cadenas enlazadas -> indice directo en el operando
    b=C["VARI"].first; n=(C["VARI"].second-12)/20; for(uint32_t i=0;i<n;i++){ uint32_t e=b+12+20*i; var.push_back({txt(u(e)),s(e+4),s(e+8)}); int k=s(e+12); uint32_t a=u(e+16); while(k-->0&&a+8<=d.size()){ uint32_t w=u(a+4),z=(w&0xf8000000u)|i; memcpy(&d[a+4],&z,4); a+=w&0x7ffffff; } }
    b=C["FUNC"].first; n=u(b); for(uint32_t i=0;i<n;i++){ uint32_t e=b+4+12*i; fun.push_back(txt(u(e))); int k=s(e+4); uint32_t a=u(e+8); while(k-->0&&a+8<=d.size()){ uint32_t w=u(a+4); memcpy(&d[a+4],&i,4); marca.push_back(a+4); a+=w&0x7ffffff; } }
    std::sort(marca.begin(),marca.end()); return true; }
SalaD Datos::sala(int i) const{ SalaD r; uint32_t e=salaPos[i]; r.n=txt(u(e)); r.w=s(e+8); r.h=s(e+12); r.vel=s(e+16); r.pers=s(e+20); r.fondo=u(e+24); r.pinta=u(e+28)!=0; r.cod=s(e+32);
    for(uint32_t q:lista(u(e+48))) r.inst.push_back({s(q),s(q+4),s(q+8),s(q+12),s(q+16),f(q+20),f(q+24),1.f,0,u(q+28),f(q+32),-1}); return r; }
// Lee una pagina (PNG) fila a fila, sin tenerla entera en memoria
bool Datos::filas(int i,const std::function<bool(int,const uint8_t*)>& cb,int& w,int& h) const{
    FILE* f=fopen(ruta.c_str(),"rb"); if(!f) return false; fseek(f,tex[i].pos,SEEK_SET); bool ok=png::filas([&](uint8_t* b,size_t n){ return fread(b,1,n,f); },w,h,cb); fclose(f); return ok; }
bool Datos::textura(int i,std::vector<uint8_t>& o,int& w,int& h) const{ w=tex[i].w; h=tex[i].h; o.resize((size_t)w*h*4); return filas(i,[&](int y,const uint8_t* p){ size_t n=(size_t)w*4; if((y+1)*n>o.size()) return false; memcpy(&o[y*n],p,n); return true; },w,h); }
