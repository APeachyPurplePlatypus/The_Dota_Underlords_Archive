// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CLogicRelay (server.dll 0x75c6b0)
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
struct CRelayLink { char unk0[0x30]; CRelayLink* m_pNext; };
static_assert(__builtin_offsetof(CRelayLink, m_pNext) == 0x30, "layout");
struct CLogicBase { void Activate(); };
struct CLogicRelay : CLogicBase {
  char unk0[0x470 - 1];
  CRelayLink* m_pLinks;
  void Schedule(float t, int n);
  void Activate();
};
static_assert(__builtin_offsetof(CLogicRelay, m_pLinks) == 0x470, "layout");
void CLogicRelay::Activate() {
  CLogicBase::Activate();
  int nLinks = 0;
  for (CRelayLink* p = m_pLinks; p; p = p->m_pNext)
    nLinks++;
  if (nLinks > 0) {
    float fTime;
    CGlobalTimeVar* p = g_pTimeVar;
    if (!p) {
      fTime = 0.0f;
    } else {
      if (!p->m_bFlagB && !p->m_bFlagA && p->m_pfnRefresh)
        p->m_pfnRefresh(1);
      fTime = p->m_flValue;
    }
    Schedule((float)(fTime + 0.01), 0);
  }
}
