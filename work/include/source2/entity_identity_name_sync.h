#pragma once
// src: str "CEntityIdentity::SetEntityName called, but there is no entity name string table " (server.dll:0xb15c10);
//      schema CEntityIdentity::m_nameStringableIndex (+0x14), m_name (+0x18), m_flags (+0x30), m_PathIndex (+0x3c);
//      verified against server.dll:0xb15a50 / client.dll:0xa6abe0 (237 B x2).
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/engine_entity_script_p24.h"
#include "source2/precache_network_tables_g12.h"

extern CEntitySystemSymbolOps* g_pEntitySystemNames;  // src: server.dll:0x12538a0, client.dll:0x111b040
extern INetworkStringTable* g_pEntityNameStringTable; // src: server.dll:0x1253780, client.dll:0x111b208
extern bool g_bNetworkEntityNames;                    // src: server.dll:0x1253788, client.dll:0x111b210

extern void UnlinkEntityIdentityName(CEntitySystemSymbolOps* pSys, CEntityIdentity* pIdent); // src: server.dll:0xb2c9c0, client.dll:0xa5a800
extern void LinkEntityIdentityName(CEntitySystemSymbolOps* pSys, CEntityIdentity* pIdent);   // src: server.dll:0xb1e4c0, client.dll:0xa4c680
extern void SetEntityIdentityNameSymbol(CEntityIdentity* pIdent, const CUtlSymbolLarge* pName, bool bForce); // src: server.dll:0xb15c10, client.dll:0xa6ad10

struct CEntityIdentityNameIndexChanger {
    static void NetworkStateChanged(void* pVar) {
        CEntityIdentity* pIdent = reinterpret_cast<CEntityIdentity*>(
            static_cast<char*>(pVar) - offsetof(CEntityIdentity, m_nameStringableIndex));
        if (pIdent && pIdent->m_pInstance) {
            pIdent->m_pInstance->NetworkStateChanged(
                offsetof(CEntityIdentity, m_nameStringableIndex),
                -1,
                ChangeAccessorFieldPathIndex_t(static_cast<uint16_t>(pIdent->m_PathIndex[0])));
        }
    }
};

using CEntityIdentityNameIndexVar = CNetworkVariableBase<int32_t, CEntityIdentityNameIndexChanger>;

void OnEntityNameStringableIndexChanged(CEntityIdentity* pIdent, const void* pOldVal, const int32_t* pNewIndex);
