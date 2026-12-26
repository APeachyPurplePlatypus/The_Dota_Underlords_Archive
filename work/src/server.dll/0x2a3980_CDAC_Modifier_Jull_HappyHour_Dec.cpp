// src: RTTI CDAC_Modifier_Jull_HappyHour (FUN_2a3980)
struct S { void Notify(void*); };
extern S* g_pSys;
struct B { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual bool Q(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void Chg(int); };
struct M : B { char unk8[0x68-8]; int m68; void Dec(); };
static_assert(__builtin_offsetof(M, m68) == 0x68, "layout");
void M::Dec() { int old = m68; if (old) { m68 = old - 1; Chg(old); if (Q()) g_pSys->Notify(this); } }
