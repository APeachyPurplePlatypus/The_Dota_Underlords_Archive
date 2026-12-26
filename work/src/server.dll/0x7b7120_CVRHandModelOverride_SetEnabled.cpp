// src: RTTI (.?AVCVRHandModelOverride@@ in server.dll:0x7b7120, 324 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h and source2/networkvar.h read-only.
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"
#include "source2/networkvar.h"

class CVRHandModelOverrideEnable;

class IVRHandOverrideManager {
public:
    void CallRegisterOverride(CVRHandModelOverrideEnable* pOverride, CBaseEntity* pOwner) {
        typedef void (*Fn)(IVRHandOverrideManager*, CVRHandModelOverrideEnable*, CBaseEntity*);
        (*reinterpret_cast<Fn* const*>(this))[0x00 / 8](this, pOverride, pOwner);
    }

    void CallUnregisterOverride(CVRHandModelOverrideEnable* pOverride, CBaseEntity* pOwner) {
        typedef void (*Fn)(IVRHandOverrideManager*, CVRHandModelOverrideEnable*, CBaseEntity*);
        (*reinterpret_cast<Fn* const*>(this))[0x08 / 8](this, pOverride, pOwner);
    }
};

extern IVRHandOverrideManager* g_pVRHandOverrideManager;

class CVRHandModelOverrideEnable : public CBaseEntity {
public:
    typedef CVRHandModelOverrideEnable ThisClass;

    void SetOverrideEnabled(bool bEnabled); // server.dll:0x7b7120 (324 B)

    void NetworkStateChanged(uint32_t nFieldOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) {
        typedef void (*Fn)(CVRHandModelOverrideEnable*, uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);
        (*reinterpret_cast<Fn* const*>(this))[0xa0 / 8](this, nFieldOffset, nArrayIndex, nPathIndex);
    }

    uint64_t m_aEntityPrefix[(0x678 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    uint16_t m_nOverrideAlign;
    CNetworkVar(bool, m_bOverrideEnabled); // +0x67a
    uint8_t m_aOverrideTail[0x7f0 - 0x67b];
    CBaseHandle m_hOverrideOwner;          // +0x7f0
};
static_assert(offsetof(CVRHandModelOverrideEnable, m_bOverrideEnabled) == 0x67a, "m_bOverrideEnabled");
static_assert(offsetof(CVRHandModelOverrideEnable, m_hOverrideOwner) == 0x7f0, "m_hOverrideOwner");

void CVRHandModelOverrideEnable::SetOverrideEnabled(bool bEnabled) {
    m_bOverrideEnabled = bEnabled;
    if (bEnabled) {
        g_pVRHandOverrideManager->CallRegisterOverride(this, GameEntityFromHandle(m_hOverrideOwner));
    } else {
        g_pVRHandOverrideManager->CallUnregisterOverride(this, GameEntityFromHandle(m_hOverrideOwner));
    }
}
