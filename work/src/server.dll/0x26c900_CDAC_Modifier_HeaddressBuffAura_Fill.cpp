// src: RTTI CDAC_Modifier_HeaddressBuffAura (FUN_26c900)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
struct KV { void SetInt(const char*, int); };
class CDAC_Modifier_HeaddressBuffAura { public: char unk0[0x840]; int f[16]; void Fill(KV* kv); };
static_assert(__builtin_offsetof(CDAC_Modifier_HeaddressBuffAura, f) == 0x840, "layout");
void CDAC_Modifier_HeaddressBuffAura::Fill(KV* kv) { kv->SetInt("defensive_health_regen", f[1]); kv->SetInt("health_regen", f[0]); }
