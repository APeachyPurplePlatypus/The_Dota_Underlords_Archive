// src: RTTI CDAC_UI_Popup_Hero (FUN_1bd5d0)
struct P { char unk0[0x70]; bool b; int n; int m; void Go(int, int); bool Apply(); };
static_assert(__builtin_offsetof(P, b) == 0x70, "layout");
static_assert(__builtin_offsetof(P, n) == 0x74, "layout");
static_assert(__builtin_offsetof(P, m) == 0x78, "layout");
bool P::Apply() { if (b && n > 0) { b = false; Go(m, n); return true; } return false; }
