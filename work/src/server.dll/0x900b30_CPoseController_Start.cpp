// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CPoseController (server.dll 0x900b30)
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
struct CPoseController {
  char unk0[0x444];
  float m_flValue;
  char unk448[0x478 - 0x448];
  bool m_bStarted;
  void Begin();
  void Prepare();
  void Apply(float f);
  void Schedule(float t, int n);
  void Start();
};
static_assert(__builtin_offsetof(CPoseController, m_flValue) == 0x444, "layout");
static_assert(__builtin_offsetof(CPoseController, m_bStarted) == 0x478, "layout");
void CPoseController::Start() {
  if (m_bStarted)
    return;
  Prepare();
  Apply(m_flValue);
  CGlobalTimeVar* p = g_pTimeVar;
  m_bStarted = true;
  float fTime;
  if (!p) {
    fTime = 0.0f;
  } else {
    if (!p->m_bFlagB && !p->m_bFlagA && p->m_pfnRefresh)
      p->m_pfnRefresh(1);
    fTime = p->m_flValue;
  }
  Schedule(fTime + 1.0f, 0);
}
