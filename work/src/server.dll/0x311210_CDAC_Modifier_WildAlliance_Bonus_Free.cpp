// src: RTTI CDAC_Modifier_WildAlliance_Bonus (FUN_311210)
struct Obj; void Fa(Obj*); void Fb(Obj*);
struct M6 { char unk0[0x840]; Obj* o; void Free(); };
static_assert(__builtin_offsetof(M6, o) == 0x840, "layout");
void M6::Free() { Obj* p = o; if (p) { Fa(p); Fb(p); } }
