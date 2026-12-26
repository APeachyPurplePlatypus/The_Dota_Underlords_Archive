// src: RTTI (.?AVCBasePlayer@@ in server.dll:0x7edc30, 204 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h and source2/networkvar.h read-only.
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"
#include "source2/networkvar.h"

template <class Changer>
class CServerNetworkEntityHandle {
public:
    void ClearIfValid() {
        if (EntityFromHandle(m_Value) != nullptr) {
            Changer::NetworkStateChanged(this);
            m_Value.m_Index = 0xFFFFFFFFu;
        }
    }
    CBaseHandle m_Value;
};

class CServerPlayerObserverReset : public CBaseEntity {
public:
    typedef CServerPlayerObserverReset ThisClass;

    void StopObserverMode(); // server.dll:0x7edc30 (204 B)

    void NetworkStateChanged(uint32_t nFieldOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) {
        typedef void (*Fn)(CServerPlayerObserverReset*, uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);
        (*reinterpret_cast<Fn* const*>(this))[0xa0 / 8](this, nFieldOffset, nArrayIndex, nPathIndex);
    }

    uint64_t m_aPlayerPrefix[(0xdb8 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    uint32_t m_nObserverFlags;           // +0xdb8
    uint32_t m_nObserverSlot;            // +0xdbc
    uint64_t m_aObserverTracks[7];       // +0xdc0..+0xdf7
    uint32_t m_nObserverTrackCount;      // +0xdf8
    CNetworkVar(bool, m_bForcedObserverMode); // +0xdfc
    uint8_t m_aObserverTransition[0x13]; // +0xdfd..+0xe0f
    int32_t m_iObserverMode;             // +0xe10
    class NetworkVar_m_hObserverTarget {
    public:
        static void NetworkStateChanged(void* pVar) {
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, m_hObserverTarget), ChangeAccessorFieldPathIndex_t());
        }
    };
    CServerNetworkEntityHandle<NetworkVar_m_hObserverTarget> m_hObserverTarget; // +0xe14
    bool m_bObserverChaseReset;          // +0xe18
};
static_assert(offsetof(CServerPlayerObserverReset, m_nObserverFlags) == 0xdb8, "m_nObserverFlags");
static_assert(offsetof(CServerPlayerObserverReset, m_bForcedObserverMode) == 0xdfc, "m_bForcedObserverMode");
static_assert(offsetof(CServerPlayerObserverReset, m_iObserverMode) == 0xe10, "m_iObserverMode");
static_assert(offsetof(CServerPlayerObserverReset, m_hObserverTarget) == 0xe14, "m_hObserverTarget");
static_assert(offsetof(CServerPlayerObserverReset, m_bObserverChaseReset) == 0xe18, "m_bObserverChaseReset");

void CServerPlayerObserverReset::StopObserverMode() {
    m_hObserverTarget.ClearIfValid();
    m_bForcedObserverMode = false;
    m_nObserverFlags &= ~8u;
    m_iObserverMode = 6;
    m_bObserverChaseReset = false;
}
