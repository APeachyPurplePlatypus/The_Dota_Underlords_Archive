// src: RTTI CItemGeneric (FUN_871db0)
struct Sub { void F2(int); };
struct M { char unk0[0x550]; Sub sub; char unk550[0x678-0x551]; bool b; char unk678[0x878-0x679]; int cnt; void F1(int*); void Base(); void Reset(); };
static_assert(__builtin_offsetof(M, sub) == 0x550, "layout");
static_assert(__builtin_offsetof(M, b) == 0x677, "layout");
static_assert(__builtin_offsetof(M, cnt) == 0x878, "layout");
void M::Reset() { if (cnt) F1(&cnt); if (b) b = false; sub.F2(0); Base(); }
