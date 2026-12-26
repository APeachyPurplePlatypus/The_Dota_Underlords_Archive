// src: RTTI CDAC_Modifier_VladmirsOffering (FUN_29b5f0)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
struct KV { void SetInt(const char*, int); };
class CDAC_Modifier_VladmirsOffering { public: char unk0[0x840]; int f[16]; void Fill(KV* kv); };
static_assert(__builtin_offsetof(CDAC_Modifier_VladmirsOffering, f) == 0x840, "layout");
void CDAC_Modifier_VladmirsOffering::Fill(KV* kv) { kv->SetInt("defensive_armor", f[0]); kv->SetInt("offensive_damage", f[1]); kv->SetInt("support_lifesteal", f[2]); kv->SetInt("damage", f[3]); kv->SetInt("armor", f[4]); kv->SetInt("lifesteal", f[5]); }
