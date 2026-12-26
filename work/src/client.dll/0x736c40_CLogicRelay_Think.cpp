// src: RTTI CLogicRelay (client.dll 0x736c40); chained function, whole chain verified on 14.16
// flags: --profile valve --toolset 14.16
// guess: layout of the global-vars object (curtime at +0x10, lazy-update callback at +0x28, flags +0x30/+0x31); names are placeholders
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
struct LinkNode_t { char unk0[0x30]; LinkNode_t *pNext; };
static_assert(__builtin_offsetof(LinkNode_t, pNext) == 0x30, "layout");
class C_BaseEntityBase { public: virtual void Init(); void BaseThink(); void SetNextThink(float t, int ctx); };
class CLogicRelay : public C_BaseEntityBase {
public:
  void Think(); // guess: method name
  char unk0[0x508 - sizeof(void*)];
  LinkNode_t *m_pLinks;
};
void CLogicRelay::Think() {
  BaseThink();
  int n = 0;
  for (LinkNode_t *p = m_pLinks; p; p = p->pNext) n++;
  if (n > 0)
    SetNextThink((float)(CurTime() + 0.01), 0);
}
