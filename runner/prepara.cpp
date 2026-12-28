// Primer arranque: si no estan los datos, se sacan del .exe de Steam que el usuario ha copiado a la carpeta del juego.
#include "gfx.h"
#include "../comun/cab.h"
#include "../comun/plat.h"
#include <cstdio>
#include <cstring>
#include <dirent.h>
static bool hay(const std::string& r){ FILE* f=fopen(r.c_str(),"rb"); if(f) fclose(f); return f!=nullptr; }
static bool acaba(const std::string& n,const char* f){ size_t k=strlen(f); if(n.size()<k) return false; for(size_t i=0;i<k;i++) if(tolower((unsigned char)n[n.size()-k+i])!=f[i]) return false; return true; }
static std::string lee1(const std::string& r){ char b[80]=""; if(FILE* f=fopen(r.c_str(),"r")){ if(!fgets(b,sizeof b,f)) b[0]=0; fclose(f); } std::string s=b; while(!s.empty()&&(unsigned char)s.back()<=32) s.pop_back(); return s; }
// Versiones comprobadas, por el tamano del .exe
static const struct{ long tam; const char* n; } VERS[]={{109810176,"Steam, build 5830773"}};
static std::string version(const std::string& exe){ long n=0; if(FILE* f=fopen(exe.c_str(),"rb")){ fseek(f,0,SEEK_END); n=ftell(f); fclose(f); } for(auto& v:VERS) if(v.tam==n) return v.n; return plat::T("versión sin comprobar","untested version"); }
bool preparaDatos(const std::string& ruta,std::string& err){
    size_t b=ruta.find_last_of("/\\"); const std::string dir=b==std::string::npos?"":ruta.substr(0,b+1),hecho=dir+"preparado.txt"; std::string exe;
    if(DIR* d=opendir(dir.empty()?".":dir.c_str())){ while(dirent* e=readdir(d)) if(acaba(e->d_name,".exe")){ exe=dir+e->d_name; break; } closedir(d); }
#ifndef __vita__
    if(hay(ruta)) return true;
#endif
    // preparado.txt se escribe al final: si se apago a medias, se repite desde el .exe
    std::string ver=lee1(hecho); if(ver.size()<4) ver=exe.empty()?"":version(exe); gfx::cargando(plat::T("Cargando","Loading"),"",ver); if(!ver.empty()) plat::registro("[datos] %s\n",ver.c_str());
    if(hay(ruta)&&(exe.empty()||hay(hecho))) return true; if(exe.empty()){ err=plat::T("Falta el juego original.\nCopia «arrest of a stone buddha.exe» de tu carpeta de Steam a ","The original game is missing.\nCopy «arrest of a stone buddha.exe» from your Steam folder to ")+dir+plat::T(" y vuelve a abrir esta aplicación."," and open this app again."); return false; }
    { const int64_t l=plat::libre(),hace=340ll<<20; plat::registro("[datos] libres %d MiB\n",(int)(l>>20)); if(l>=0&&l<hace){ err=plat::T("No hay sitio en la tarjeta de memoria.\nHacen falta 340 MB libres y quedan ","Not enough space on the memory card.\n340 MB are needed and there are only ")+std::to_string((int)(l>>20))+" MB."; return false; } }
    gfx::cargando(plat::T("Preparando los datos del juego (1 de 2)","Preparing game data (1 of 2)"),plat::T("Solo la primera vez. No cierres el juego","First run only. Do not close the app"),ver);
    double t=plat::segundos(),ult=-1; plat::registro("[datos] preparo %s\n",exe.c_str());
    for(int i=0;i<3;i++) gfx::barra(0,plat::T("Leyendo el .exe de Steam...","Reading the Steam .exe...")); bool ok=vs::extractCab(exe,dir.empty()?".":dir.substr(0,dir.size()-1),[](const std::string& n){ return !acaba(n,".exe")&&!acaba(n,".dll"); },[&](const char*,float k){ double h=plat::segundos(); if(h-ult>.1){ ult=h; gfx::barra(k,plat::T("Copiando archivos","Copying files")); } },err);
    if(!ok){ plat::registro("[error] datos: %s\n",err.c_str()); err=plat::T("No se pudieron sacar los datos del juego.\nVuelve a copiar el .exe de Steam: puede estar incompleto. Detalle: ","The game data could not be read.\nCopy the Steam .exe again: it may be incomplete. Detail: ")+err; return false; } if(!hay(ruta)){ err=plat::T("Ese .exe no es el de «Arrest of a stone Buddha» de Steam.","That .exe is not the Steam version of «Arrest of a stone Buddha»."); return false; }
    if(FILE* f=fopen(hecho.c_str(),"w")){ fputs((ver+"\n").c_str(),f); fclose(f); } plat::registro("[datos] preparados en %.1f s\n",plat::segundos()-t); return true; }
