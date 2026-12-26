// src: RTTI CDAC_Modifier_Bristleback_QuillSpray (FUN_15a5c0)
struct V3 { float x, y, z; };
struct PM { void Fx(int, int, V3*); };
extern PM* g_pPM;
struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();  virtual int V(); char unk8[0x840-8]; int h; void Go(); };
static_assert(__builtin_offsetof(M, h) == 0x840, "layout");
void M::Go() { int v = V(); float s = (float)v * 0.5f; V3 a; a.x = s; a.y = s; a.z = s; g_pPM->Fx(h, 3, &a); }
