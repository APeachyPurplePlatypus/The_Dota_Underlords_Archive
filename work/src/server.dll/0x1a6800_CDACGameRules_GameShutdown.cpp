// src: RTTI CDACGameRules (FUN_1a6800)
struct AssertInfo { const void* p; };
extern "C" __declspec(dllimport) bool AssertMsg_ConditionFailed(const AssertInfo*, const char*, const char*, const char*);
extern int g_anchor;
#define ASSERT_MSG(expr, fn) do { if (!(expr)) { static const AssertInfo s_info = { &g_anchor }; if (AssertMsg_ConditionFailed(&s_info, "Assertion Failed in function %s():\n%s", fn, #expr)) __debugbreak(); } } while (0)
struct Obj; Obj* Inst(); void Fx(Obj*, int, const char*); void Fy(Obj*);
struct Msg { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Del(int); };
struct Sys { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();  virtual void Reg(void*); };
extern Sys* g_pSys;
struct R { char unk0[0x90]; char blk[0x3a8-0x90]; int m3a8; char unk3ac[0xb58-0x3ac]; Msg* pMsg; void* pMsg2; void Fin(); void GameShutdown(); };
static_assert(__builtin_offsetof(R, blk) == 0x90, "layout");
static_assert(__builtin_offsetof(R, m3a8) == 0x3a8, "layout");
static_assert(__builtin_offsetof(R, pMsg) == 0xb58, "layout");
static_assert(__builtin_offsetof(R, pMsg2) == 0xb60, "layout");
void R::GameShutdown() {
    Fx(Inst(), 0, "GameShutdown"); Fy(Inst());
    if (pMsg) pMsg->Del(1);
    pMsg = 0;
    ASSERT_MSG(!pMsg2, "CDACGameRules::GameShutdown");
    Sys* s = g_pSys; m3a8 = 0; s->Reg(blk); Fin();
}
