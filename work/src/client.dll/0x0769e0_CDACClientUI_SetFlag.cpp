// src: RTTI CDACClientUI (FUN_0769e0)
struct S { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();  virtual void F(void*, bool); };
extern S* g_pS;
struct P { char unk0[0x4a]; bool f; char unk4b[5]; void* h; void Set(bool); };
static_assert(__builtin_offsetof(P, f) == 0x4a, "layout");
static_assert(__builtin_offsetof(P, h) == 0x50, "layout");
void P::Set(bool v) { if (v != f) { if (v) { g_pS->F(h, true); f = true; } else { g_pS->F(h, false); f = false; } } }
