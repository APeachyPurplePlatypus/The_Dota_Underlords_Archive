// src: RTTI (.?AVCBasePlayer@@ in server.dll:0x8f0a20, 324 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h and source2/networkvar.h read-only.
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"
#include "source2/networkvar.h"

template <class Changer>
class CServerNetworkUseTargetHandle {
public:
    void ClearIfValid() {
        if (EntityFromHandle(m_Value) != nullptr) {
            Changer::NetworkStateChanged(this);
            m_Value.m_Index = 0xFFFFFFFFu;
        }
    }
    CBaseHandle m_Value;
};

class CUsableEntityView : public CBaseEntity {
public:
    void CallUse(CBaseEntity* pActivator, CBaseEntity* pCaller, int32_t nUseType, float flValue) {
        typedef void (*Fn)(CUsableEntityView*, CBaseEntity*, CBaseEntity*, int32_t, float);
        (*reinterpret_cast<Fn* const*>(this))[0x390 / 8](this, pActivator, pCaller, nUseType, flValue);
    }
};

class CServerPlayerStopUsing : public CBaseEntity {
public:
    typedef CServerPlayerStopUsing ThisClass;

    bool ClearUseEntityIfMatching(CBaseEntity* pExpected); // server.dll:0x8f0a20 (324 B)

    void NetworkStateChanged(uint32_t nFieldOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) {
        typedef void (*Fn)(CServerPlayerStopUsing*, uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);
        (*reinterpret_cast<Fn* const*>(this))[0xa0 / 8](this, nFieldOffset, nArrayIndex, nPathIndex);
    }

    bool CallHasActiveUseEntity() {
        typedef bool (*Fn)(CServerPlayerStopUsing*);
        return (*reinterpret_cast<Fn* const*>(this))[0xfb8 / 8](this);
    }

    CBaseEntity* CallGetActiveUseEntity() {
        typedef CBaseEntity* (*Fn)(CServerPlayerStopUsing*);
        return (*reinterpret_cast<Fn* const*>(this))[0x10f0 / 8](this);
    }

    uint64_t m_aPlayerUsePrefix[(0xda4 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    uint32_t m_nUseHandleAlign;
    class NetworkVar_m_hUseEntity {
    public:
        static void NetworkStateChanged(void* pVar) {
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, m_hUseEntity), ChangeAccessorFieldPathIndex_t());
        }
    };
    CServerNetworkUseTargetHandle<NetworkVar_m_hUseEntity> m_hUseEntity; // +0xda4
};
static_assert(offsetof(CServerPlayerStopUsing, m_hUseEntity) == 0xda4, "m_hUseEntity");

bool CServerPlayerStopUsing::ClearUseEntityIfMatching(CBaseEntity* pExpected) {
    if (!CallHasActiveUseEntity()) {
        return false;
    }
    if (pExpected && pExpected != CallGetActiveUseEntity()) {
        return false;
    }
    CUsableEntityView* pTarget = static_cast<CUsableEntityView*>(GameEntityFromHandle(m_hUseEntity.m_Value));
    pTarget->CallUse(this, this, 0, 0.0f);
    m_hUseEntity.ClearIfValid();
    return true;
}
