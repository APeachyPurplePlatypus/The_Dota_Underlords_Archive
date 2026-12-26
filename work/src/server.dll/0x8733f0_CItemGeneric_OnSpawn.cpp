// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CItemGeneric (server.dll 0x8733f0)
struct CGlobalTimeVar {
  unsigned long long unk0;
  unsigned long long unk8;
  float m_flValue;
  unsigned int unk14;
  unsigned long long unk18;
  unsigned long long unk20;
  void (*m_pfnRefresh)(int);
  char m_bFlagA;
  char m_bFlagB;
};
extern CGlobalTimeVar* g_pTimeVar;
struct CItemBase { void Spawn(); };
struct CItemGeneric : CItemBase {
  typedef void (CItemGeneric::*ThinkFn_t)();
  void Think();
  void SetContextThink(ThinkFn_t fn, float flTime, unsigned int nHash, long long nCtx);
  void Schedule(float t, int n);
  void OnSpawn(int nMode);
};
void CItemGeneric::OnSpawn(int nMode) {
  CItemBase::Spawn();
  if (nMode == 0) {
    SetContextThink(&CItemGeneric::Think, 0.0f, 0, 0);
    float fTime = 0.0f;
    CGlobalTimeVar* p = g_pTimeVar;
    if (p) {
      if (!p->m_bFlagB && !p->m_bFlagA && p->m_pfnRefresh)
        p->m_pfnRefresh(1);
      fTime = p->m_flValue;
    }
    Schedule(fTime + 0.1f, 0);
  }
}
