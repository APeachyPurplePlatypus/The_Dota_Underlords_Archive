// src: RTTI CDAC_Modifier_Radiance (FUN_2841e0)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
struct KV { void SetInt(const char*, int); };
class CDAC_Modifier_Radiance { public: char unk0[0x840]; int f[16]; void Fill(KV* kv); };
static_assert(__builtin_offsetof(CDAC_Modifier_Radiance, f) == 0x840, "layout");
void CDAC_Modifier_Radiance::Fill(KV* kv) { kv->SetInt("aura_radius", f[1]); kv->SetInt("aura_healing", f[4]); kv->SetInt("aura_damage", f[0]); kv->SetInt("miss_percent", f[5]); }
