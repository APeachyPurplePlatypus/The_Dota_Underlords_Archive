// src: RTTI CDAC_UI_Hud (FUN_153690)
struct AssertInfo { const void* p; };
extern "C" __declspec(dllimport) bool AssertMsg_ConditionFailed(const AssertInfo*, const char*, const char*, const char*);
extern int g_anchor;
#define ASSERT_MSG(expr, fn) do { if (!(expr)) { static const AssertInfo s_info = { &g_anchor }; if (AssertMsg_ConditionFailed(&s_info, "Assertion Failed in function %s():\n%s", fn, #expr)) __debugbreak(); } } while (0)
struct App { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();  virtual bool IsInToolsMode(); };
extern App* g_pApplication;
struct Hud { void A(); void B(); };
struct Sec { void On(); };
void Sec::On() { ASSERT_MSG(g_pApplication->IsInToolsMode(), "CDAC_UI_Hud::OnGameManagerDefinitionSetActivated"); if (g_pApplication->IsInToolsMode()) { Hud* h = (Hud*)((char*)this - 0x50); h->A(); h->B(); } }
