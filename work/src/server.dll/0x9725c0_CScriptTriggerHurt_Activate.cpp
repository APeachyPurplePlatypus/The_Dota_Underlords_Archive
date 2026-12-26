// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CScriptTriggerHurt (server.dll 0x9725c0)
struct CGlobalTimeVar {
  char unk0[0x10];
  float m_flValue;
  char unk14[0x28 - 0x14];
  void (*m_pfnRefresh)(int);
  char m_bFlagA;
  char m_bFlagB;
};
static_assert(__builtin_offsetof(CGlobalTimeVar, m_flValue) == 0x10, "layout");
static_assert(__builtin_offsetof(CGlobalTimeVar, m_pfnRefresh) == 0x28, "layout");
static_assert(__builtin_offsetof(CGlobalTimeVar, m_bFlagA) == 0x30, "layout");
static_assert(__builtin_offsetof(CGlobalTimeVar, m_bFlagB) == 0x31, "layout");
extern CGlobalTimeVar* g_pTimeVar;
struct CBaseTrigger { void Activate(); };
struct CScriptTriggerHurt : CBaseTrigger {
  char unk0[0x1b8 - 1];
  void* m_pScript;
  typedef void (CScriptTriggerHurt::*ThinkFn_t)();
  void Think();
  void SetContextThink(ThinkFn_t fn, float flTime, unsigned int nHash, long long nCtx);
  void Schedule(float t, int n);
  void Activate();
};
static_assert(__builtin_offsetof(CScriptTriggerHurt, m_pScript) == 0x1b8, "layout");
void CScriptTriggerHurt::Activate() {
  CBaseTrigger::Activate();
  if (!m_pScript) {
    SetContextThink(&CScriptTriggerHurt::Think, 0.0f, 0, 0);
    float fTime = 0.0f;
    CGlobalTimeVar* p = g_pTimeVar;
    if (p) {
      if (!p->m_bFlagB && !p->m_bFlagA && p->m_pfnRefresh)
        p->m_pfnRefresh(1);
      fTime = p->m_flValue;
    }
    Schedule(fTime, 0);
  }
}
