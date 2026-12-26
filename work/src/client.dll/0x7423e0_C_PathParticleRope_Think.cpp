// flags: --profile valve --toolset 14.16  (chained function, whole chain verified)
// src: RTTI C_PathParticleRope (client.dll 0x7423e0)
// guess: layout of the global-vars object (curtime +0x10, lazy-update callback +0x28, flags +0x30/+0x31); names are placeholders
struct CGlobalVarsLazy {
  char unk0[0x10];
  float curtime;
  char unk14[0x14];
  void (*pfnUpdate)(int);
  bool bFlagA;
  bool bFlagB;
  float GetCurTime() {
    if (!bFlagB && !bFlagA && pfnUpdate) pfnUpdate(1);
    return curtime;
  }
};
static_assert(__builtin_offsetof(CGlobalVarsLazy, curtime) == 0x10, "layout");
static_assert(__builtin_offsetof(CGlobalVarsLazy, pfnUpdate) == 0x28, "layout");
static_assert(__builtin_offsetof(CGlobalVarsLazy, bFlagA) == 0x30, "layout");
static_assert(__builtin_offsetof(CGlobalVarsLazy, bFlagB) == 0x31, "layout");
extern CGlobalVarsLazy *gpGlobals;
inline float CurTime() { return !gpGlobals ? 0.0f : gpGlobals->GetCurTime(); }
class C_PathParticleRope {
public:
  void Think();
  bool ShouldUpdate();
  void StartRope();
  char unk0[0x510];
  int m_nState;
  char unk514[0x5b0 - 0x514];
  float m_flTime;
};
static_assert(__builtin_offsetof(C_PathParticleRope, m_nState) == 0x510, "layout");
static_assert(__builtin_offsetof(C_PathParticleRope, m_flTime) == 0x5b0, "layout");
void C_PathParticleRope::Think() {
  if (m_flTime > 0.0f && gpGlobals && !(m_flTime > gpGlobals->GetCurTime()) && ShouldUpdate() && m_nState != 2) {
    m_nState = 2;
    StartRope();
  }
}
