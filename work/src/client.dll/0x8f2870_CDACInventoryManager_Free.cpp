// src: RTTI CDACInventoryManager (FUN_8f2870)
struct Obj; void Fa(Obj*); void Fb(Obj*);
struct M { char unk0[0x10]; Obj* o; void Free(); };
static_assert(__builtin_offsetof(M, o) == 0x10, "layout");
void M::Free() { Obj* p = o; if (p) { Fa(p); Fb(p); } o = 0; }
