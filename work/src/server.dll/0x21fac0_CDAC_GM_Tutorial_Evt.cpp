// src: RTTI CDAC_GM_Tutorial (FUN_21fac0)
struct Str { union { char buf[16]; const char* p; }; unsigned long long size; unsigned long long cap; const char* c_str() const { return cap >= 16 ? p : buf; } };
struct E { char unk0[0x18]; Str* s; char unk20[0x40-0x20]; int type; };
static_assert(__builtin_offsetof(E, s) == 0x18, "layout");
static_assert(__builtin_offsetof(E, type) == 0x40, "layout");
struct M { char unk0[8]; int cnt; void Fn(const char*); void On(void*, E* e); };
static_assert(__builtin_offsetof(M, cnt) == 0x8, "layout");
void M::On(void*, E* e) { if (e->type == 0x26) Fn(e->s->c_str()); cnt++; }
