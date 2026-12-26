// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CTriggerActiveWeaponDetect (server.dll 0x982720)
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
struct CTriggerActiveWeaponDetect : CBaseTrigger {
  char unk0[0x7c0 - 1];
  int m_nWeapons;
  typedef void (CTriggerActiveWeaponDetect::*ThinkFn_t)();
  void Think();
  void SetContextThink(ThinkFn_t fn, float flTime, unsigned int nHash, long long nCtx);
  void Activate();
};
static_assert(__builtin_offsetof(CTriggerActiveWeaponDetect, m_nWeapons) == 0x7c0, "layout");
void CTriggerActiveWeaponDetect::Activate() {
  CBaseTrigger::Activate();
  if (m_nWeapons > 0) {
    float fTime;
    CGlobalTimeVar* p = g_pTimeVar;
    if (!p) {
      fTime = 0.0f;
    } else {
      if (!p->m_bFlagB && !p->m_bFlagA && p->m_pfnRefresh)
        p->m_pfnRefresh(1);
      fTime = p->m_flValue;
    }
    SetContextThink(&CTriggerActiveWeaponDetect::Think, fTime, 0x83a49ef3, 0);
  }
}
