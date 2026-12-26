// src: RTTI CDAC_Modifier_Barricade_Aura (FUN_2260b0)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
struct KV { void SetInt(const char*, int); };
class CDAC_Modifier_Barricade_Aura { public: char unk0[0x840]; int f[16]; void Fill(KV* kv); };
static_assert(__builtin_offsetof(CDAC_Modifier_Barricade_Aura, f) == 0x840, "layout");
void CDAC_Modifier_Barricade_Aura::Fill(KV* kv) { kv->SetInt("range", f[0]); kv->SetInt("offensive_return", f[2]); }
