// src: RTTI CDAC_Modifier_Pangolier_ShieldCrash_Buff (FUN_3096c0)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
struct Out { int i; float f; long long q; };
class CDAC_Modifier_Pangolier_ShieldCrash_Buff { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();  virtual int V(); char unk8[0x850-8]; int n; Out* Get(Out* o); };
static_assert(__builtin_offsetof(CDAC_Modifier_Pangolier_ShieldCrash_Buff, n) == 0x850, "layout");
Out* CDAC_Modifier_Pangolier_ShieldCrash_Buff::Get(Out* o) { int v = V() * n; o->i = 1; o->q = 0; o->f = (float)(-v); return o; }
