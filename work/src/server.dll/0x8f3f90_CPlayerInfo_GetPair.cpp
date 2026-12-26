// src: RTTI CPlayerInfo (FUN_8f3f90)
struct T { double d; int i; T() {} T(const T& o) : d(o.d), i(o.i) {} };
struct Ent { char pad[0x108]; T t; };
void Refresh(Ent*);
struct Inner { char pad[0x1a0]; Ent* e; };
struct CPlayerInfo { void* pad; Inner* in; T Get(); };
T CPlayerInfo::Get() { Ent* e = in->e; Refresh(e); return e->t; }
