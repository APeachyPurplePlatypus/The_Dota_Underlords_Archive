// src: RTTI CDAC_Modifier_WildAlliance_Inspire (FUN_312820)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
struct KV { void SetInt(const char*, int); };
class CDAC_Modifier_WildAlliance_Inspire { public: char unk0[0x840]; int f[16]; void Fill(KV* kv); };
static_assert(__builtin_offsetof(CDAC_Modifier_WildAlliance_Inspire, f) == 0x840, "layout");
void CDAC_Modifier_WildAlliance_Inspire::Fill(KV* kv) { kv->SetInt("armor", f[1]); kv->SetInt("hp_regen", f[2]); }
