// src: RTTI CDAC_UI_Popup_Season1Intro (FUN_1cf5e0)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
struct O { ~O(); };
struct S { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();  virtual void R(void*); };
extern S* g_pS;
class CDAC_UI_Popup_Season1Intro { public: char unk0[0x58]; void* h; O* o; void Free(); };
static_assert(__builtin_offsetof(CDAC_UI_Popup_Season1Intro, h) == 0x58, "layout");
static_assert(__builtin_offsetof(CDAC_UI_Popup_Season1Intro, o) == 0x60, "layout");
void FreeSized(void*, unsigned);
void Fin(O*);
void CDAC_UI_Popup_Season1Intro::Free() { O* p = o; if (p) { Fin(p); FreeSized(p, 0x10); } if (h) g_pS->R(h); }
