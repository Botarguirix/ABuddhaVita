// Lo que anade el port: un menu de opciones (SELECT + START), los logros guardados en la consola y el contador de FPS. Se guarda en opciones_port.ini.
#include "extra.h"
#include "gfx.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <set>
using namespace plat;
std::string leeJuego(const std::string& n,bool& ok); bool escribeJuego(const std::string& n,const std::string& t);
namespace extra {
// la letra del juego no trae acentos: los textos del port van con la suya
static double letraAncho(const std::string& s,double e){ return gfx::rotuloAncho(s,e>2.5?1.15f:1.f); }
static void letra(double x,double y,const std::string& s,double e,uint32_t bgr,double,int hal){ if(hal==1) x-=letraAncho(s,e)/2; gfx::rotulo((float)(int)x,(float)y+4,s,(bgr&255)<<16|(bgr&0xff00)|(bgr>>16&255),e>2.5?1.15f:1.f); }
static const char* ARCH="opciones_port.ini"; static const int OPC=5;
static int panel=1,verFps=0,liso=1;   // panel: gatillos tactiles, 0 no 1 trasero arriba 2 trasero entero 3 delante
static bool noGuarda=false,abierto=false,suelta=false; static int cur=0; static uint32_t ult=0; static double msM=16.7;

static void leeLogros(); static int cuantos();
static void guarda(){ if(noGuarda) return; char b[80]; snprintf(b,80,"panel=%d\nfps=%d\nliso=%d\n",panel,verFps,liso); if(!escribeJuego(ARCH,b)) registro("[extra] no pude guardar %s\n",ARCH); }
void iniciar(bool prueba){ noGuarda=prueba; bool ok; std::string t=leeJuego(ARCH,ok); if(!ok) t=leeJuego("mods.ini",ok); // nombre de las primeras versiones
    if(ok) for(size_t p=0;p<t.size();){ size_t f=t.find('\n',p); if(f==std::string::npos) f=t.size(); std::string x=t.substr(p,f-p); p=f+1; size_t q=x.find('='); if(q==std::string::npos) continue; std::string k=x.substr(0,q); int v=atoi(x.c_str()+q+1); if(k=="panel"&&v>=0&&v<4) panel=v; if(k=="fps") verFps=v==1; if(k=="liso") liso=v==1; }
    leeLogros(); ponTactil(panel); registro("[extra] logros %d; fps %d, gatillos tactiles %d, imagen a 60 %d\n",cuantos(),verFps,panel,liso); }
bool suave(){ return liso; }
// Logros: el juego decide cuando se ganan (los de Steam); aqui se guardan en logros.ini, con aviso y lista
struct Logro{ const char* id,*es,*en,*des,*den; bool oculto; };
static const Logro L[]={{"ACH_CAR","Al volante","Behind the wheel","Escapar en coche","Escape by car",false},{"ACH_NORMAL","Profesional","Professional","Los 8 trabajos en normal","All 8 jobs on normal",false},{"ACH_HARD","Sangre fría","Cold blood","Los 8 trabajos en difícil","All 8 jobs on hard",false},{"ACH_INSANE","Sin límite","No limit","El juego lo da junto con «Sangre fría»","The game gives it with «Cold blood»",false},{"ACH_SUICIDE_YES","Primer final","First ending","Ver uno de los finales","See one of the endings",true},{"ACH_SUICIDE_NO","Segundo final","Second ending","Ver el otro final","See the other ending",true}};
static const int NL=6; static const char* ARL="logros.ini"; static std::set<std::string> ganados; static bool lista=false; static std::vector<std::string> cola; static double tAviso=-1;
static void leeLogros(){ bool ok; std::string t=leeJuego(ARL,ok); if(!ok) return; for(auto& l:L) if(("\n"+t).find(std::string("\n")+l.id+"=1")!=std::string::npos) ganados.insert(l.id); }
bool logro(const std::string& id){ return ganados.count(id)>0; }
void gana(const std::string& id){ if(!ganados.insert(id).second) return; registro("[logro] %s\n",id.c_str()); cola.push_back(id); if(noGuarda) return; std::string t; for(auto& g:ganados) t+=g+"=1\n"; if(!escribeJuego(ARL,t)) registro("[extra] no pude guardar %s\n",ARL); }
static int cuantos(){ int n=0; for(auto& l:L) n+=ganados.count(l.id)>0; return n; }

static void toca(int o,int d){ if(o==0) verFps=!verFps; if(o==1) panel=(panel+(d<0?3:1))%4; if(o==2) liso=!liso; if(o==3){ if(d==0) lista=true; return; } if(o==4){ if(d==0) abierto=false; return; } ponTactil(panel); guarda(); }
bool paso(Mando& m,double ms){ msM+=(std::min(ms,200.)-msM)*.05;
    if(!abierto){ if(suelta){ if(m.b){ m.b=m.pulsado=0; m.mb=0; return false; } suelta=false; } if((m.b&SELECT)&&(m.b&START)&&(m.pulsado&(SELECT|START))){ abierto=true; cur=0; m.pulsado=0; ult=m.b; return true; } return false; }
    uint32_t p=m.b&~ult; ult=m.b; if(lista){ if(p&(CRUZ|CIRC|START|SELECT)) lista=false; m.b=m.pulsado=0; m.mb=0; return true; } if(p&ARR) cur=(cur+OPC-1)%OPC; if(p&ABA) cur=(cur+1)%OPC; if(p&IZQ) toca(cur,-1); if(p&DER) toca(cur,1); if(p&CRUZ) toca(cur,0); if((p&CIRC)||((p&(SELECT|START))&&(m.b&SELECT)&&(m.b&START))) abierto=false;
    if(!abierto) suelta=true; m.b=m.pulsado=0; m.mb=0; return true; }

static void caja(float x,float y,float w,float h,uint32_t c,int al){ uint8_t r=c&255,g=c>>8&255,b=c>>16&255,a=(uint8_t)al; gfx::V v[6]={{x,y,0,0,0,r,g,b,a},{x+w,y,0,1,0,r,g,b,a},{x+w,y+h,0,1,1,r,g,b,a},{x,y,0,0,0,r,g,b,a},{x+w,y+h,0,1,1,r,g,b,a},{x,y+h,0,0,1,r,g,b,a}}; gfx::tri(-1,v,6); }
static const uint32_t ORO=0x40a0ff,CLARO=0xe0f0f0,GRIS=0xa8b0ae;   // color en BGR, como GameMaker
static void aviso(){ if(cola.empty()) return; double h=segundos(); if(tAviso<0) tAviso=h; double t=h-tAviso; if(t>4.5){ cola.erase(cola.begin()); tAviso=-1; return; } float s=(float)std::min(1.,std::min(t/.25,(4.5-t)/.25)),y=-74+90*s; for(auto& l:L) if(cola[0]==l.id){ caja(280,y,400,64,0x4060d8,255); caja(283,y+3,394,58,0x100d0a,250); caja(300,y+16,20,16,0x40c0f0,255); caja(307,y+32,6,8,0x40c0f0,255); caja(302,y+40,16,5,0x40c0f0,255); letra(500,y-3,T("Logro conseguido","Achievement unlocked"),2,ORO,1,1); letra(500,y+23,T(l.es,l.en),2,CLARO,1,1); } }
static void menuLogros(){ caja(0,0,960,544,0,150); caja(90,50,780,444,0x5f6b52,255); caja(93,53,774,438,0x100d0a,245); letra(480,60,T("LOGROS","ACHIEVEMENTS")+" "+std::to_string(cuantos())+"/"+std::to_string(NL),3,ORO,1,1); int i=0; for(auto& l:L){ bool g=ganados.count(l.id)>0; float y=118.f+i++*56; caja(124,y+14,22,22,g?0x40c0f0:0x404440,255); letra(168,y-6,g||!l.oculto?T(l.es,l.en):"???",2,g?CLARO:GRIS,1,0); letra(168,y+18,g||!l.oculto?T(l.des,l.den):T("Logro oculto","Hidden achievement"),2,GRIS,g?1:.7,0); } letra(480,456,T("Círculo: volver","Circle: back"),2,GRIS,1,1); }
void dibuja(){ if(!abierto&&!verFps&&cola.empty()) return; using namespace gfx; vaciar(); shader(-1); tocado(); E=Estado(); tocado(); float id[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}; matriz(2,id); orto(0,0,960,544);
    if(verFps){ char b[40]; snprintf(b,40,"%.0f FPS",msM>0?1000/msM:0); caja(4,4,(float)letraAncho(b,2)+16,30,0,170); letra(12,-3,b,2,CLARO,1,0); }
    if(!abierto) aviso(); if(abierto&&lista) menuLogros(); else if(abierto){ const std::string P[]={T("apagados","off"),T("panel trasero, arriba","rear pad, top"),T("panel trasero entero","whole rear pad"),T("pantalla","touchscreen")}; caja(0,0,960,544,0,150); caja(90,90,780,364,0x5f6b52,255); caja(93,93,774,358,0x100d0a,245); letra(480,104,T("OPCIONES DEL PORT","PORT OPTIONS"),3,ORO,1,1);
        std::string Q[OPC]={T("Mostrar FPS: ","Show FPS: ")+(verFps?T("sí","yes"):T("no","no")),T("Gatillos táctiles: ","Touch triggers: ")+P[panel],T("Imagen: ","Picture: ")+(liso?T("60 suave","60 smooth"):T("30 original","30 original")),T("Logros: ","Achievements: ")+std::to_string(cuantos())+"/"+std::to_string(NL),T("Volver al juego","Back to the game")};
        const std::string A[OPC]={T("Cuadros por segundo, arriba a la izquierda","Frames per second, top left"),T("Hacen de L2 y R2","They work as L2 and R2"),T("La velocidad del juego es la misma en las dos","Game speed is the same in both"),T("Cruz: ver la lista","Cross: see the list"),T("SELECT + START también cierra este menú","SELECT + START also closes this menu")};
        for(int i=0;i<OPC;i++){ float y=164.f+i*40; if(i==cur) caja(112,y+10,736,33,0x2a3a30,255); letra(136,y,Q[i],3,i==cur?ORO:CLARO,1,0); } letra(480,384,A[cur],2,GRIS,1,1); letra(480,416,T("Izq. / der.: cambiar    Cruz: elegir    Círculo: volver","Left / right: change    Cross: select    Circle: back"),2,GRIS,1,1); }
    vaciar(); tocado(); }
}
