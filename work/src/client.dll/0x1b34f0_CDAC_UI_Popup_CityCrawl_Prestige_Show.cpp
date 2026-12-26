// src: RTTI CDAC_UI_Popup_CityCrawl_Prestige (FUN_1b34f0)
struct H { int v; };
struct S { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();  virtual void Play(H*, const char*, int, bool, short, void*, int); };
extern S* g_pSnd;
struct P { char unk0[0x58]; int lvl; void Notify(const char*, int); void Go(); };
static_assert(__builtin_offsetof(P, lvl) == 0x58, "layout");
void P::Go() { Notify("prestige_level", lvl); if (g_pSnd) { H h; g_pSnd->Play(&h, "UL_MusicStinger.CityCrawl_PrestigeP", -1, true, -1, 0, 0); } }
