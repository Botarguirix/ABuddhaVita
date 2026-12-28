// --piloto 1|2|3: juega solo la historia, pulsando botones como una persona. SOLO PARA PRUEBAS.
// 1: sin ayudas. 2: con ayuda (vida y balas repuestas, una pastilla para poder terminar el dia). 3: como el 2 y adelanta la espera en casa hasta las 18. No toca nada mas del juego.
struct Piloto{ int modo=0; uint32_t b=0; int p=0; std::string rm; int ultLoc=-9,ultMis=-9,ultMs=-99,quieto=0; float ultX=0; int muertes=0; int paso0=0; bool fin=false; int limite=9000,ini=0;
    static double n(Obj* o,const char* c,double d=0){ if(!o) return d; Val v=R.leer(o,R.id(c),false); return v.esNum()?v.num():d; }
    static void pon(Obj* o,const char* c,double x){ if(o) o->v[R.id(c)]=Val(x); }
    static Inst* I(Obj* o){ return (Inst*)o; }
    void pulsa(uint32_t q,int cada=8){ if(p%cada<2) b|=q; }           // pulsacion corta repetida
    void anda(double de,double a){ if(a>de) b|=DER; else b|=IZQ; }
    // va a [x1,x2] (en my_x = x + 10*mira) y alli pulsa q
    void ve(Obj* pl,double x1,double x2,uint32_t q){ double m=n(pl,"my_x",I(pl)->x); if(m>x1+1&&m<x2-1) pulsa(q,10); else anda(m,(x1+x2)/2); }
    void mision(Obj* s,Obj* pl){ int L=(int)n(s,"location"),ms=(int)n(pl,"motion_status"); double mira=n(pl,"facing_right",1); bool jefe=n(s,"boss_alive")>0;
        if(modo>=2&&ms<199){ if(n(pl,"hp")<10) pon(pl,"hp",10); if(n(pl,"bullets")<4) pon(pl,"bullets",15); if(n(pl,"gun_equip")<1) pon(pl,"gun_equip",1); }
        if(ms==75){ pulsa(DER,20); return; } if(ms==801||ms==802){ b|=BOT_R; return; } if(ms==804){ b|=BOT_R; pulsa(CUAD,20); return; } if(ms==901){ b|=ARR; return; } if(ms>=199) return;
        // enemigo vivo mas cercano a la vista
        Obj* e=nullptr; double d=1e9; int vivos=0; bool blanco=false; for(auto& i:R.insts){ Inst* k=(Inst*)i.b; if(!k->viva||R.D.obj[k->o].n!="obj_enemy_9") continue; int z=(int)n(k,"motion_status"); if(!(z<50||z==100)) continue; vivos++; if(std::fabs(k->y-I(pl)->y)>60) continue; double q=std::fabs(k->x-I(pl)->x); if(q<d){ d=q; e=k; } }
        double alcance=n(I(e?e:pl),"enemy_type")>=10&&e&&jefe?26:150; blanco=e&&d<alcance;
        static const int fin_[]={5,15,30,34,38,42,46}; bool acaba=false; for(int z:fin_) acaba|=z==L; /* en los lugares sin fin de enemigos, dispara un rato y avanza otro */ if(blanco&&L!=36&&L!=26&&(acaba||jefe||p%180<80)){ b|=BOT_R; double lado=I(e)->x>I(pl)->x?1:-1; if(lado!=mira&&ms<=11) b|=lado>0?DER:IZQ; else pulsa(CUAD,8); return; }
        if(ms>=9&&ms<=36){ if(ms==23||ms==24||ms==22) return; /* suelta R para guardar el arma */ }
        if(ms>2&&ms!=6&&ms!=9&&ms!=10&&ms!=21) return;
        if(jefe&&e&&L==3){ anda(I(pl)->x,I(e)->x); return; }
        switch(L){ case 3: ve(pl,55,97,ARR); break; case 2: ve(pl,58,106,ARR); break; case 27: ve(pl,1217,1257,ARR); break; case 35: ve(pl,1107,1147,ARR); break; case 23: if(I(pl)->y>0) ve(pl,230,242,ARR); else ve(pl,1480,1500,ARR); break;
            case 25: { static const int r[]={106,147,180,221,254,295,328,369,402,443}; int k=0; while(k<10&&I(pl)->y>=r[k]) k++; b|=k%2?IZQ:DER; break; }   // escalera en zigzag
            case 5: vivos?busca(pl,s):ve(pl,177,194,ABA); break; case 30: vivos?busca(pl,s):ve(pl,130,147,ABA); break; case 38: vivos?busca(pl,s):ve(pl,234,251,ABA); break;
            case 34: vivos?busca(pl,s):ve(pl,1075,1085,ABA); break; case 42: vivos?busca(pl,s):ve(pl,480,490,ABA); break; case 46: vivos?busca(pl,s):ve(pl,417,457,ABA); break; case 15: ve(pl,325,347,ABA); break;
            case 37: b|=I(pl)->y<122?DER:IZQ; break; default: b|=DER; } }
    void busca(Obj* pl,Obj*){ Obj* e=nullptr; double d=1e9; for(auto& i:R.insts){ Inst* k=(Inst*)i.b; if(!k->viva||R.D.obj[k->o].n!="obj_enemy_9") continue; int z=(int)n(k,"motion_status"); if(!(z<50||z==100)) continue; double q=std::fabs(k->x-I(pl)->x); if(q<d){ d=q; e=k; } } if(e&&d>120) anda(I(pl)->x,I(e)->x); }
    void paz(Obj* s,Obj* pl){ int L=(int)n(s,"location"),ms=(int)n(pl,"motion_status"); if(Lugares::de("obj_dialog_M_66")||Lugares::de("obj_phrase_68")){ pulsa(CUAD,10); return; }
        if(ms==300||ms==302){ pulsa(BOT_R,40); if(p%40<30) b|=BOT_R; return; } if(ms==301||ms==303){ b|=BOT_R; if(ms==303) pulsa(CUAD,20); return; }
        if(n(pl,"took_pills")>0) return; if(ms==30){ pulsa(ARR,20); return; } if(ms==40){ pulsa(DER,20); return; }
        if(L==6){ double h=n(s,"hour"); if(h>=6&&h<18&&ms<=2){ if(modo==3) pon(s,"hour",18); return; } /* el juego no deja dormir antes de las 18 */ if(ms<=2||ms==6||ms==9||ms==10){ if(modo>=2){ if(n(s,"pills")<1) pon(s,"pills",1); } b|=BOT_R; if(ms==10) pulsa(CUAD,20); } else if(ms>30) pulsa(ARR,20); return; }
        if(ms>2&&ms!=6){ pulsa(ARR,30); if(p%30>=15&&p%30<17) b|=DER; return; }
        switch(L){ case 1: ve(pl,1764,1798,ARR); break; case 20: case 22: case 48: case 19: case 11: case 7: case 8: case 10: b|=IZQ; break; case 17: ve(pl,359,382,ARR); break; case 9: ve(pl,74,93,ARR); break; case 47: b|=IZQ; break; default: b|=IZQ; } }
    // devuelve false cuando la historia ha terminado o se ha atascado
    bool paso(Mando& m){ if(!modo||R.pasos<ini) return true; p=(int)R.pasos; b=0; const std::string& q=R.S.n; Obj* s=Lugares::de("obj_stats_10"); int L=(int)n(s,"location"),mi=(int)n(s,"mission");
        if(q!=rm||L!=ultLoc||mi!=ultMis){ plat::registro("[piloto] paso %d: %s, lugar %d, mision %d, dia %d/%d, faltan %d, avisos %d\n",p,q.c_str(),L,mi,(int)n(s,"day"),(int)n(s,"month"),(int)n(s,"days_to_mission"),(int)R.falta.size()); if(q=="rm_gameover_7") muertes++; if(q=="rm_credits_11"&&rm!=q) paso0=p; rm=q; ultLoc=L; ultMis=mi; quieto=0; }
        if(++quieto>limite){ Obj* pl=Lugares::de("obj_player_7"); if(!pl) pl=Lugares::de("obj_world_player_29"); plat::registro("[piloto] ATASCADO en %s, lugar %d, mision %d: x %.0f y %.0f estado %.0f\n",q.c_str(),L,mi,pl?I(pl)->x:-1.f,pl?I(pl)->y:-1.f,n(pl,"motion_status")); return false; }
        if(q=="rm_lang_13"&&m.b!=0) return true;   // el guion elige el idioma
        if(q=="rm_lang_13"&&quieto<70) return true;
        if(q=="rm_world_5"){ if(n(s,"work_mode")>0) paso0=p; if(Obj* pl=Lugares::de("obj_player_7")) mision(s,pl); else if(Obj* w=Lugares::de("obj_world_player_29")){ Obj* tr=Lugares::de("obj_train_37"); if(tr&&n(tr,"train_status")==2&&n(tr,"in_the_train")==0) ve(w,325,347,ABA); } }
        else if(q=="rm_peace_9"){ if(Obj* pl=Lugares::de("obj_world_player_29")) paz(s,pl); }
        else if(q=="rm_work_14"&&Lugares::de("obj_world_player_29")){ Obj* w=Lugares::de("obj_world_player_29"); int e=(int)n(w,"motion_status"); if(paso0>0){ plat::registro("[piloto] FIN: trabajo hecho, %d muertes\n",muertes); return false; }
            if(n(w,"work_chosen")>0){ if(e==30||e==33) pulsa(ARR,20); else if(e==40) pulsa(DER,20); else if(e<=2||e==6) ve(w,107,130,ARR); } }
        else if(q=="rm_sniper_8"){ if(Obj* r=Lugares::de("obj_sniper_rifle_28")){ b|=BOT_R; float x=I(r)->x,y=I(r)->y; if(x<262) b|=DER; else if(x>264) b|=IZQ; if(y>78) b|=ARR; else if(y<75) b|=ABA; if(x>=258&&x<=268&&y>=74&&y<=79) pulsa(CUAD,20); } }
        else if(q=="rm_credits_11"){ pulsa(CUAD,60); if(p-paso0>limite/2){ plat::registro("[piloto] FIN: creditos, %d muertes\n",muertes); return false; } }
        else if((q=="rm_title_2"||q=="rm_menu_12")&&paso0){ plat::registro("[piloto] FIN: vuelta al titulo tras los creditos, %d muertes\n",muertes); return false; }
        else pulsa(CUAD,30);
        m.pulsado=b&~m.b; m.b=b; m.lx=m.ly=0; return true; } };

// --ruta "L10,14;X230+;ARR*20;ARR+CUAD*3;W60;E": pasea y prueba cosas sueltas. SOLO PARA PRUEBAS. Empieza en el primer paseo (o en --rutaDesde).
// Llugar,hora[,x[,mira]] entra en un lugar; Xn[+|-] anda hasta n y mira a la derecha o a la izquierda; BOT+BOT*n mantiene botones; Wn espera; E escribe el estado; Vobj.var=n pone un valor; Mn espera hasta que el jugador este en el estado n
struct Ruta{ std::string t; int desde=0; size_t i=0; int c=0; uint32_t ant=0; std::vector<std::string> o; bool lista=false;
    static double n(Obj* z,const char* c,double d=0){ if(!z||z->v.find(R.id(c))==z->v.end()) return d; return Piloto::n(z,c,d); }
    void estado(const char* q){ Obj* s=Lugares::de("obj_stats_10"),*w=Lugares::de("obj_world_player_29"); std::string e; for(auto& z:R.insts){ Inst* k=(Inst*)z.b; if(!k->viva) continue; const std::string& m=R.D.obj[k->o].n; if(m=="obj_NPC_63"||m=="obj_dialog_M_66"||m=="obj_phrase_68"||m=="obj_cinema_76"||m=="obj_glass_72"||m=="obj_music_fade_32"){ char b[120]; snprintf(b,120," %s(id %.0f x %.0f est %.0f op %.0f)",m.c_str()+4,n(k,"char_id",-1),k->x,n(k,"motion_status",-1),n(k,"store_options",-1)); e+=b; } }
        plat::registro("[ruta] %-14s paso %d sala %s lugar %.0f hora %.0f:%02.0f x %.0f y %.0f est %.0f ani %.0f mira %.0f abrigo %.0f pastillas %.0f tabaco %.0f avisos %d%s\n",q,(int)R.pasos,R.S.n.c_str(),n(s,"location"),n(s,"hour"),n(s,"minute"),w?((Inst*)w)->x:-1.f,w?((Inst*)w)->y:-1.f,n(w,"motion_status",-1),n(w,"ani_index",-1),n(w,"facing_right"),n(w,"coat_wear"),n(s,"pills"),n(s,"cigarettes"),(int)R.falta.size(),e.c_str()); }
    bool paso(Mando& m){ if(t.empty()||R.pasos<desde) return true; if(!lista&&!desde&&R.S.n!="rm_peace_9") return true; if(!lista){ lista=true; for(size_t p=0;p<=t.size();){ size_t f=t.find(';',p); if(f==std::string::npos) f=t.size(); if(f>p) o.push_back(t.substr(p,f-p)); p=f+1; } }
        Obj* s=Lugares::de("obj_stats_10"),*w=Lugares::de("obj_world_player_29"); uint32_t b=0; for(int v=0;v<20;v++){ if(i>=o.size()){ estado("fin"); plat::registro("[ruta] FIN\n"); return false; } const std::string& q=o[i]; const char* a=q.c_str()+1; auto sig=[&]{ i++; c=0; };
            if(q=="E"){ estado("estado"); sig(); continue; }
            if(q[0]=='V'){ size_t d=q.find('.'),g=q.find('='); if(Obj* z=Lugares::de(q.substr(1,d-1).c_str())) z->v[R.id(q.substr(d+1,g-d-1))]=Val(atof(q.c_str()+g+1)); sig(); continue; }
            if(q[0]=='L'&&isdigit((unsigned char)*a)){ if(!c){ double l=0,h=12,x=160,f=1; sscanf(a,"%lf,%lf,%lf,%lf",&l,&h,&x,&f); auto pon=[&](const char* k,double y){ s->v[R.id(k)]=Val(y); }; pon("location",l); pon("hour",h); pon("minute",0); pon("pl_x",x); pon("pl_facing_right",f); pon("cutscene_id",0); R.irA=9; } if(++c>40){ estado(q.c_str()); sig(); continue; } break; }
            if(q[0]=='W'){ if(++c>atoi(a)){ sig(); continue; } break; }
            if(q[0]=='M'){ if(n(w,"motion_status",-1)==atoi(a)){ sig(); continue; } if(++c>900){ plat::registro("[ruta] NO LLEGA %s\n",q.c_str()); estado(q.c_str()); return false; } break; }
            if(q[0]=='X'){ if(!w) break; double x=n(w,"my_x",((Inst*)w)->x),d=atof(a),f=n(w,"facing_right"); char u=q.back(); int k=(int)n(w,"motion_status"); if(std::fabs(x-d)<=2){ int z=u=='+'?1:u=='-'?-1:0; if((!z||z==f)&&k==0){ sig(); continue; } if(z&&z!=f) b=z>0?DER:IZQ; } else b=x<d?DER:IZQ; if(++c>1500){ plat::registro("[ruta] NO LLEGA %s\n",q.c_str()); estado(q.c_str()); return false; } break; }
            static const std::pair<const char*,uint32_t> B[]={{"ARR",ARR},{"ABA",ABA},{"IZQ",IZQ},{"DER",DER},{"CRUZ",CRUZ},{"CIRC",CIRC},{"CUAD",CUAD},{"TRI",TRI},{"R",BOT_R},{"L",BOT_L}}; size_t e=q.find('*'); int k=e==std::string::npos?3:atoi(q.c_str()+e+1); std::string z="+"+q.substr(0,e)+"+"; uint32_t y=0; for(auto& u:B) if(z.find(std::string("+")+u.first+"+")!=std::string::npos) y|=u.second;
            if(++c>k){ sig(); if(i<o.size()&&o[i].find('+')==std::string::npos) break; continue; } b=y; break; }
        m.pulsado=b&~ant; ant=b; m.b=b; m.lx=m.ly=0; return true; } };
