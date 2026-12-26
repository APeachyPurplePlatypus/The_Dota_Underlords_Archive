// src: RTTI CDAC_DB_Page_Play (FUN_0d2bd0)
struct Obj { char unk0[0x24]; int f; };
static_assert(__builtin_offsetof(Obj, f) == 0x24, "layout");
struct G { char unk0[0xa0]; Obj* o; };
static_assert(__builtin_offsetof(G, o) == 0xa0, "layout");
extern G* g_pG;
void Fa(Obj*); 
struct M { void Fb(int); void Fc(); void Go(); };
void M::Go() { Obj* o = g_pG->o; o->f = 1; Fa(o); Fb(0); Fc(); }
