// src: RTTI CDAC_Modifier_Synergy_SpiritBrother (FUN_343a70)
struct M4 { char unk0[0x90]; float x, y; void Base(); void Init(); };
static_assert(__builtin_offsetof(M4, x) == 0x90, "layout");
static_assert(__builtin_offsetof(M4, y) == 0x94, "layout");
void M4::Init() { Base(); x = -1.0f; y = 0.0f; }
