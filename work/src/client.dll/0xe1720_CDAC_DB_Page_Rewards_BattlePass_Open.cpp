// src: RTTI CDAC_DB_Page_Rewards_BattlePass (FUN_e1720)
#include <cstdint>
struct H { int v; H() : v(0) {} };
struct SndS { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();  virtual void Play(H*, const char*, int, bool, short, void*, int); };
struct US { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();  virtual void R(void*); };
extern US* g_pUS; extern SndS* g_pSnd;
struct Obj { char pad[0x1d8]; uint64_t f; bool b; void Fy(uint64_t*); };
struct P { char pad[0x28]; Obj* o; char pad2[0x3c-0x30]; int h; void* Fx(int); void Go(); };
void P::Go() {
    US* u = g_pUS; u->R(Fx(0));
    H hh;
    if (g_pSnd) g_pSnd->Play(&hh, "UL_MusicStinger.BattlepassOpen", -1, true, -1, 0, 0);
    h = hh.v;
    Obj* ob = o; uint64_t a = ob->f; ob->b = true; ob->Fy(&a);
}
