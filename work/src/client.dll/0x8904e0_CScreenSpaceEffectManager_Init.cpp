// flags: --profile valve --toolset 14.16  (chained function, whole chain verified)
// src: RTTI CScreenSpaceEffectManager (client.dll 0x8904e0); str "-filmgrain", str "filmgrain"
// guess: method/member names are placeholders; vtable roles inferred from call shape
#include "../../include/source2/tier0_commandline.h"
class CScreenSpaceEffect {
public:
  virtual void Start();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Enable(bool bEnable);
  virtual bool IsEnabled();
};
struct EffectNode_t { char unk0[8]; CScreenSpaceEffect *pEffect; EffectNode_t *pNext; };
static_assert(__builtin_offsetof(EffectNode_t, pEffect) == 0x8, "layout");
static_assert(__builtin_offsetof(EffectNode_t, pNext) == 0x10, "layout");
extern EffectNode_t *g_pEffectList;
class CScreenSpaceEffectManager {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual CScreenSpaceEffect *FindEffect(const char *pszName);
  void Init();
};
void CScreenSpaceEffectManager::Init() {
  if (CommandLine()->FindParm("-filmgrain", 0))
    FindEffect("filmgrain")->Enable(true);
  for (EffectNode_t *p = g_pEffectList; p; p = p->pNext) {
    CScreenSpaceEffect *pEffect = p->pEffect;
    if (pEffect) {
      bool bEnabled = pEffect->IsEnabled();
      pEffect->Start();
      pEffect->Enable(bEnabled);
    }
  }
}
