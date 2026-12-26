// src: RTTI CDACCameraParamsBlender (FUN_63d8a0)
struct IP { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();  virtual bool V(); };
struct B { int unk0; int unk4; int n; int unkc; IP** p; bool Any(); };
static_assert(__builtin_offsetof(B, n) == 0x8, "layout");
static_assert(__builtin_offsetof(B, p) == 0x10, "layout");
bool B::Any() { for (int i = 0; i < n; i++) { if (p[i]->V()) return true; } return false; }
