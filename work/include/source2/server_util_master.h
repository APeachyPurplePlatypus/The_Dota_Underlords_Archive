#pragma once
// src: public Source SDK game/server/util.cpp UTIL_IsMasterTriggered (multisource masters); str "Master was null or not a
//      master!\n" (server.dll:0x969050, 0x969fa0).
#include "server_entity_name_search.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

enum { FCAP_MASTER = 0x10000000 }; // guess: value (the tested bit of server.dll:0x9690b4)

inline bool UTIL_IsMasterTriggered(CUtlSymbolLarge iszMaster, CBaseEntity* pActivator) {
    if (iszMaster.m_pString) {
        CBaseEntity* pMaster = FindEntityByName(nullptr, iszMaster, nullptr, pActivator);
        if (pMaster && (pMaster->GetHierarchyTransmitFlags() & FCAP_MASTER))
            return pMaster->IsTriggered(pActivator);
        Warning("Master was null or not a master!\n");
    }
    return true;
}
