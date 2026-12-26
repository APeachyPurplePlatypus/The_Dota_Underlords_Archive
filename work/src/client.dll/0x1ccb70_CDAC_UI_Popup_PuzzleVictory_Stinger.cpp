// src: RTTI CDAC_UI_Popup_PuzzleVictory (FUN_1ccb70)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
struct H { int v; };
struct S { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();  virtual void Play(H*, const char*, int, bool, short, void*, int); };
extern S* g_pSnd;
class CDAC_UI_Popup_PuzzleVictory { public: void PlayMusicStinger(); };
void CDAC_UI_Popup_PuzzleVictory::PlayMusicStinger() { if (g_pSnd) { H h; g_pSnd->Play(&h, "UL_MusicStinger.PuzzleComplete", -1, true, -1, 0, 0); } }
