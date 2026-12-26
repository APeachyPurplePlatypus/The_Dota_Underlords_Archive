// src: RTTI CDAC_PB_Bot2 (FUN_2e0e50)
struct G { char unk0[0x158]; int a; int b; };
static_assert(__builtin_offsetof(G, a) == 0x158, "layout");
static_assert(__builtin_offsetof(G, b) == 0x15c, "layout");
extern G* g_pG;
struct M { char unk0[0x1b2]; bool f; bool Step(); void Run(); };
static_assert(__builtin_offsetof(M, f) == 0x1b2, "layout");
void M::Run() { G* g = g_pG; f = true; if (g->a == 1 && g->b == 0) { do { f = true; } while (Step()); } }
