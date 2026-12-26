// src: schema (CGlobalVarsBase::maxClients +0x14, CEntityIdentity stride 0x78), server.dll:0x8f0e40 (165 B)
#include <cstdint>

struct CBaseEntity_8f0e40 {
    void** m_pVTable;

    bool IsPlayer() {
        typedef bool (*Fn)(CBaseEntity_8f0e40*);
        return reinterpret_cast<Fn>(m_pVTable[0x498 / 8])(this);
    }

    void SetPlayerState(bool bEnable) {
        typedef void (*Fn)(CBaseEntity_8f0e40*, bool);
        reinterpret_cast<Fn>(m_pVTable[0xd38 / 8])(this, bEnable);
    }
};

struct CGameRules_8f0e40 {
    void** m_pVTable;

    bool IsMultiplayer() {
        typedef bool (*Fn)(CGameRules_8f0e40*);
        return reinterpret_cast<Fn>(m_pVTable[0x1d8 / 8])(this);
    }
};

struct CGlobalVars_8f0e40 {
    uint8_t m_aHead[0x14];
    int32_t m_nMaxClients;
};

struct CEntityIdentity_8f0e40 {
    CBaseEntity_8f0e40* m_pInstance;
    void* m_pClass;
    uint32_t m_EHandle;
    uint8_t m_aTail[0x78 - 0x14];
};

struct CEntitySystem_8f0e40 {
    uint8_t m_aHead[0x18];
    CEntityIdentity_8f0e40* m_pChunks[64];
};

struct CInputData_8f0e40 {
    CBaseEntity_8f0e40* m_pActivator;
};

extern CGameRules_8f0e40* g_pGameRules_8f0e40;
extern CGlobalVars_8f0e40* gpGlobals_8f0e40;
extern CEntitySystem_8f0e40* g_pEntitySystem_8f0e40;

inline CBaseEntity_8f0e40* LookupPlayerByIndex_8f0e40(int32_t nIndex) {
    if (nIndex <= 0 || nIndex > gpGlobals_8f0e40->m_nMaxClients) {
        return nullptr;
    }
    CEntityIdentity_8f0e40* pChunk = g_pEntitySystem_8f0e40->m_pChunks[nIndex / 512];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity_8f0e40* pId = &pChunk[nIndex % 512];
    if (!pId || (pId->m_EHandle & 0x7fff) != static_cast<uint32_t>(nIndex)) {
        return nullptr;
    }
    CBaseEntity_8f0e40* pEnt = pId->m_pInstance;
    if (!pEnt) {
        return nullptr;
    }
    return pEnt->IsPlayer() ? pEnt : nullptr;
}

inline CBaseEntity_8f0e40* GetLocalPlayer_8f0e40() {
    if (g_pGameRules_8f0e40->IsMultiplayer() || gpGlobals_8f0e40->m_nMaxClients > 1) {
        return nullptr;
    }
    return LookupPlayerByIndex_8f0e40(1);
}

void InputDisablePlayerState_8f0e40(void* pSelf, CInputData_8f0e40& inputData) {
    (void)pSelf;
    CBaseEntity_8f0e40* pPlayer = (inputData.m_pActivator && inputData.m_pActivator->IsPlayer())
        ? inputData.m_pActivator
        : GetLocalPlayer_8f0e40();
    if (pPlayer) {
        pPlayer->SetPlayerState(false);
    }
}
