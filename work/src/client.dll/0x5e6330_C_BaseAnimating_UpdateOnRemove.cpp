// src: RTTI (.?AVC_DynamicProp@@ / .?AVC_BaseAnimating@@ / .?AVC_DevtestHierarchy2@@ in client.dll:0x5e6330);
//      schema C_BaseAnimating, C_BaseModelEntity, CGlowProperty in work/schemas/client.dll.json.
// client.dll:0x5e6330 (340 B): C_DynamicProp::UpdateOnRemove (declared in client_props.h:155; BaseAnimating UpdateOnRemove body).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/client_props.h"
#include "source2/entity_handle_parts.h"
#include "source2/client_world.h"

class IGlowObjectManagerHandle {
public:
    virtual void v00();
    virtual void v01();
    virtual void UnregisterGlowObject(CEntityHandle hEntity); // slot 2 (+0x10)
};
extern IGlowObjectManagerHandle* g_pGlowObjectManager; // src: client.dll:0x10ab850

extern void Animating_ResetMuzzleFlash(C_BaseAnimating* pEnt, int32_t nMode); // src: client.dll:0x5ea1f0

class ISoundTokenManager {
public:
    virtual uint16_t CreateSoundToken(int32_t nEntIndex);  // slot 0 (+0x00)
    virtual uint16_t ReleaseSoundToken(uint16_t nToken);   // slot 1 (+0x08)
};
extern ISoundTokenManager g_SoundTokenManager; // src: client.dll:0x10bd940

struct CAnimRopesSoundToken {
    void* m_pRopesHead;       // +0x00
    void* m_pRopesTail;       // +0x08
    uint64_t m_nRopesAlloc;   // +0x10
    uint64_t m_nRopesCount;   // +0x18
    uint64_t m_nRopesFlags;   // +0x20
    uint16_t m_nSoundToken;   // +0x28 (+0x768 in C_BaseAnimating)
};
static_assert(offsetof(CAnimRopesSoundToken, m_nSoundToken) == 0x28, "CAnimRopesSoundToken::m_nSoundToken");

struct CGlowPropertyManager {
    void* m_pVTable;          // +0x00
    uint64_t m_nManagerId;    // +0x08
    uint64_t m_nManagerFlags; // +0x10
    int32_t m_nGlowCount;     // +0x18
    CGlowProperty** m_pGlows; // +0x20

    int32_t Find(const CGlowProperty* pGlow) const {
        for (int32_t i = 0; i < m_nGlowCount; ++i) {
            if (m_pGlows[i] == pGlow) {
                return i;
            }
        }
        return -1;
    }

    void FastRemove(int32_t nElem) {
        if (m_nGlowCount > 0) {
            if (nElem != m_nGlowCount - 1) {
                memcpy(&m_pGlows[nElem], &m_pGlows[m_nGlowCount - 1], sizeof(CGlowProperty*));
            }
            --m_nGlowCount;
        }
    }

    void FindAndFastRemove(const CGlowProperty* pGlow) {
        int32_t nElem = Find(pGlow);
        if (nElem != -1) {
            FastRemove(nElem);
        }
    }
};
static_assert(offsetof(CGlowPropertyManager, m_nGlowCount) == 0x18, "m_nGlowCount");
static_assert(offsetof(CGlowPropertyManager, m_pGlows) == 0x20, "m_pGlows");

extern CGlowPropertyManager* g_pGlowPropertyManager; // src: client.dll:0x11422e0

template <typename T>
static inline void SetNetVar(T& dst, const T& val) {
    if (dst != val) {
        dst = val;
    }
}

void C_DynamicProp::UpdateOnRemove() {
    m_builtRagdoll = false;
    BaseAnimatingPostModel();
    Animating_ResetMuzzleFlash(this, -2);
    SetNetVar(m_HandPoses[24], static_cast<uint8_t>(0));

    CGlowProperty* pGlow = &m_Glow;
    pGlow->m_pOuter = nullptr;
    SetNetVar(pGlow->m_iGlowType, 0);
    SetNetVar(pGlow->m_nGlowRange, 0);
    SetNetVar(pGlow->m_nGlowRangeMin, 0);
    Color clrDefault;
    clrDefault.r = 0;
    clrDefault.g = 0;
    clrDefault.b = 0;
    clrDefault.a = 255;
    uint32_t nRawColor;
    memcpy(&nRawColor, &clrDefault, sizeof(nRawColor));
    pGlow->m_iGlowTeam = -1;
    SetNetVar(pGlow->m_glowColorOverride, nRawColor);
    pGlow->m_bGlowing[0] = 0;
    SetNetVar(pGlow->m_bFlashing, false);

    g_pGlowPropertyManager->FindAndFastRemove(pGlow);

    CAnimRopesSoundToken* pRopes = reinterpret_cast<CAnimRopesSoundToken*>(m_Ropes);
    uint16_t nToken = pRopes->m_nSoundToken;
    if (nToken != 0) {
        ISoundTokenManager* pMgr = &g_SoundTokenManager;
        pRopes->m_nSoundToken = pMgr->ReleaseSoundToken(nToken);
    }

    if (m_bGlowRegistered) {
        uint32_t hEnt;
        if (m_pEntity) {
            uint32_t nHandle = m_pEntity->m_EHandle;
            int32_t nSerial = static_cast<int32_t>(nHandle >> CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS)
                - static_cast<int32_t>(m_pEntity->m_flags & 1u);
            uint32_t nEntry = (nHandle == CEntityHandle::INVALID_EHANDLE_INDEX)
                ? CEntityHandle::ENT_ENTRY_MASK
                : (nHandle & CEntityHandle::ENT_ENTRY_MASK);
            hEnt = (static_cast<uint32_t>(nSerial) << CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry;
        } else {
            hEnt = CEntityHandle::INVALID_EHANDLE_INDEX;
        }
        IGlowObjectManagerHandle* pGlowMgr = g_pGlowObjectManager;
        if (pGlowMgr) {
            pGlowMgr->UnregisterGlowObject(CEntityHandle(hEnt));
        }
    }

    World_BaseUpdateOnRemove(this);
}
