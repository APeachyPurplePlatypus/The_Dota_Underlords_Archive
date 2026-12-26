// src: RTTI CDAC_UI_Popup_Heropedia_Synergy (FUN_1c0df0)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
struct E { int a; int id; };
class CDAC_UI_Popup_Heropedia_Synergy { public: char unk0[0x5c]; int x; int y; void Fa(int); void Fb(int); bool OnEvent(E* e); };
static_assert(__builtin_offsetof(CDAC_UI_Popup_Heropedia_Synergy, x) == 0x5c, "layout");
static_assert(__builtin_offsetof(CDAC_UI_Popup_Heropedia_Synergy, y) == 0x60, "layout");
bool CDAC_UI_Popup_Heropedia_Synergy::OnEvent(E* e) { int id = e->id; if (id == 0x46) { Fa(0); return true; } if (id == 0x5b) { Fb(y); return true; } if (id == 0x59) { Fb(x); return true; } return false; }
