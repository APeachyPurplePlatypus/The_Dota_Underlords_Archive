// src: RTTI CDAC_Item_AnessixsGift (FUN_220c60)
#include <cstdint>
struct E { char pad[0x50]; uint64_t f; };
struct S { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();  virtual E* Find(int); };
extern S* g_pS;
struct M { char pad[0x538]; int id; uint64_t Get(); };
uint64_t M::Get() { E* e = g_pS->Find(id); if (e) return e->f; return 0; }
