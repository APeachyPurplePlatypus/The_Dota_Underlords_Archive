// src: RTTI (.?AVCControllerHapticsManager@@ in client.dll), str "CControllerHapticsManager::PlayHapticEffect" (0x83a440 caller);
//      client.dll:0x83a2b0 (351 B, 3ch): CControllerHapticsManager::PlayHapticEffect(int32_t, CVRHapticEffectDesc*, float).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"

struct CVRHapticEffectDesc;

// src: guess - 0x28 B active haptic effect playback entry allocated by CControllerHapticsManager::PlayHapticEffect
struct ActiveHapticEffect_t {
    CVRHapticEffectDesc* m_pEffect; // +0x00
    int32_t m_nSampleIndex;         // +0x08
    float m_flScale;                // +0x0c
    float m_flStartTime;            // +0x10
    float m_flLastPulseTime;        // +0x14
    float m_flNextPulseTime;        // +0x18
    float m_flEndTime;              // +0x1c
    int32_t m_nFlags;               // +0x20
    int32_t m_nRepeatCount;         // +0x24

    ActiveHapticEffect_t()
        : m_flStartTime(-1.0f), m_flLastPulseTime(-1.0f), m_nFlags(0) {}
};
static_assert(sizeof(ActiveHapticEffect_t) == 0x28, "ActiveHapticEffect_t size");

class CControllerHapticsManager {
public:
    virtual ~CControllerHapticsManager();

    void PlayHapticEffect(int32_t nHand, CVRHapticEffectDesc* pEffect, float flScale);

    void* m_pPulseBinding;                                // +0x08
    void* m_pEffectBinding;                               // +0x10
    CUtlVector<CVRHapticEffectDesc*> m_vecEffects;        // +0x18
    CUtlVector<ActiveHapticEffect_t*> m_vecActive[4];     // +0x30
};
static_assert(offsetof(CControllerHapticsManager, m_vecEffects) == 0x18, "m_vecEffects offset");
static_assert(offsetof(CControllerHapticsManager, m_vecActive) == 0x30, "m_vecActive offset");

// src: str "CControllerHapticsManager::PlayHapticEffect" (client.dll:0x83a2b0, 351 B, 3ch)
void CControllerHapticsManager::PlayHapticEffect(int32_t nHand, CVRHapticEffectDesc* pEffect, float flScale) {
    if (!pEffect)
        return;

    ActiveHapticEffect_t* pActive = new ActiveHapticEffect_t;
    pActive->m_nSampleIndex = 0;
    pActive->m_nRepeatCount = 0;
    pActive->m_flScale = flScale;
    pActive->m_pEffect = pEffect;
    pActive->m_flNextPulseTime = -1.0f;
    pActive->m_flEndTime = -1.0f;
    m_vecActive[nHand].AddToTail(pActive);
}
