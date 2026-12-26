// src: RTTI CDAC_Modifier_Broodmother_Spin_Web_Thinker (FUN_148b60)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
struct KV { void SetInt(const char*, int); };
class CDAC_Modifier_Broodmother_Spin_Web_Thinker { public: char unk0[0x840]; int f[16]; void Fill(KV* kv); };
static_assert(__builtin_offsetof(CDAC_Modifier_Broodmother_Spin_Web_Thinker, f) == 0x840, "layout");
void CDAC_Modifier_Broodmother_Spin_Web_Thinker::Fill(KV* kv) { kv->SetInt("speed", f[4]); kv->SetInt("attack_speed", f[5]); kv->SetInt("casting_speed", f[6]); }
