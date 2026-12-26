// src: RTTI .?AVCNotifyManager@@ (IEntityListener vtable server.dll:0xe34ad8, slot 0; client form 0x2b5ca0_CNotifyManager_OnEntityCreated.cpp)
// Link-time (/GL) group around CEntityDebugGameSystem::AddBits, which does not use its object; the link drops that argument and the
// last one of DoInsert. A link narrows a parameter to the values it sees, so a caller that passes the bits on as a variable belongs
// to the group: 0x3ee510.
// Real neighbours that do NOT match in this link: 0x3f5090 OnEntityCreated (no row) and 0x3ee510 SetDebugBits (its text
// matches as an object file of its own). The link expands AddBits and ToggleBits in them; the shipped code calls them. Open point: why
// (three callers of ToggleBits did not help).
#include "source2/entity_class_init.h"
#include "source2/entity_debug_game_system.h"
#include "source2/interfaces/iapplication.h"
#include "source2/notify_manager.h"
#include "../server.dll/0x3ee510_SetDebugBits.cpp"

// The two wildcard tests of an entity identity (declared here because CEntityIdentity itself has no methods yet).
class CEntityIdentityWildcard : public CEntityIdentity {
public:
    bool BMatchesName(const char* pszPattern) const;      // src: server.dll:0xb159c0
    bool BMatchesClassName(const char* pszPattern) const; // src: server.dll:0xb152f0 guess: name (client form 0xa6a4e0)
};

inline int32_t EntityDebugBitsMap_t::DoLookup(uint32_t nHandle, uint32_t nHash) const {
    if (m_nUsed == 0)
        return -1;
    uint32_t nMask = static_cast<uint32_t>(m_nTableSize - 1);
    EntityDebugBitsNode_t* pTable = m_pNodes;
    uint32_t nHome = nHash & nMask;
    uint32_t nSlot = nHome;
    uint32_t nFirst = pTable[nHome].m_nFlagsAndHash;
    if (((nFirst & nMask) | static_cast<uint32_t>(static_cast<int32_t>(nFirst) >> 31)) != nHome)
        return -1;
    while (true) {
        EntityDebugBitsNode_t& entry = pTable[nSlot];
        uint32_t nFlags = entry.m_nFlagsAndHash;
        if (((nFlags & nMask) | static_cast<uint32_t>(static_cast<int32_t>(nFlags) >> 31)) == nHome) {
            if (((nFlags ^ nHash) & 0x3FFFFFFFu) == 0 && entry.m_nHandle == nHandle)
                return static_cast<int32_t>(nSlot);
            if (nFlags & 0x40000000u)
                return -1;
        }
        nSlot = (nSlot + 1) & nMask;
    }
}

inline int32_t EntityDebugBitsMap_t::DoInsertUnconstructed(uint32_t nHash) {
    if (!m_bSizeLocked && 4 * (m_nUsed + 1) > 3 * m_nTableSize)
        DoRealloc((4 * (m_nUsed + 1)) / 3);
    ++m_nUsed;
    uint32_t nNewFlags = (nHash & 0x3FFFFFFFu) | 0x40000000u;
    uint32_t nMask = static_cast<uint32_t>(m_nTableSize - 1);
    uint32_t nHome = nHash & nMask;
    EntityDebugBitsNode_t* pTable = m_pNodes;
    uint32_t nCurrent = pTable[nHome].m_nFlagsAndHash;
    if (((nCurrent & nMask) | static_cast<uint32_t>(static_cast<int32_t>(nCurrent) >> 31)) == nHome) {
        nNewFlags &= ~0x40000000u;
        BumpEntry(nHome);
    } else if (static_cast<int32_t>(nCurrent) >= 0) {
        BumpEntry(nHome);
    }
    pTable[nHome].m_nFlagsAndHash = nNewFlags;
    return static_cast<int32_t>(nHome);
}

// server.dll:0x413100, called by AddBits only
int32_t EntityDebugBitsMap_t::DoInsert(uint32_t nHandle, const uint64_t& nBits, uint32_t nHash, bool* pDidInsert) {
    int32_t i = DoLookup(nHandle, nHash);
    if (i == -1) {
        i = DoInsertUnconstructed(nHash);
        EntityDebugBitsNode_t& entry = m_pNodes[i];
        entry.m_nHandle = nHandle;
        entry.m_nBits = nBits;
        if (pDidInsert)
            *pDidInsert = true;
    } else if (pDidInsert) {
        *pDidInsert = false;
    }
    return i;
}

// server.dll:0x3ebe60 (213 B)
void CEntityDebugGameSystem::AddBits(EntityDebugBitsMap_t& bits, CEntityInstance* pEntity, uint64_t nBits) {
    if (!pEntity || !nBits)
        return;
    int32_t i = bits.Insert(pEntity, nBits);
    uint64_t& nEntityBits = bits.m_pNodes[i].m_nBits;
    nEntityBits |= nBits;
}

// server.dll:0x3ebf40 (365 B)
void CEntityDebugGameSystem::ToggleBits(EntityDebugBitsMap_t& bits, CEntityInstance* pEntity, uint64_t nBits) {
    if (!pEntity || !nBits)
        return;
    int32_t i = bits.Find(GetEntityRefEHandle(pEntity));
    if (i == -1) {
        const CEntityClass* pClass = static_cast<const CEntityClass*>(pEntity->m_pEntity->m_pClass);
        const char* pszName = EntityNameOrEmpty(pEntity);
        DevMsg("Debug bits toggled on '%s' (class='%s', index='%d')\n", pszName, pClass->m_pClassInfo->m_pszClassName, pEntity->GetEntityIndex().Get());
        AddBits(m_DebugOverlays, pEntity, nBits & ~OVERLAY_NOT_SET_BY_TOGGLE);
        return;
    }
    bits.m_pNodes[i].m_nBits ^= nBits;
    if (!bits.m_pNodes[i].m_nBits) {
        const CEntityClass* pClass = static_cast<const CEntityClass*>(pEntity->m_pEntity->m_pClass);
        const char* pszName = EntityNameOrEmpty(pEntity);
        DevMsg("Debug bits toggled off '%s' (class='%s', index='%d')\n", pszName, pClass->m_pClassInfo->m_pszClassName, pEntity->GetEntityIndex().Get());
        bits.RemoveAt(i);
    }
}

// server.dll:0x3f5090 (222 B), does not match yet: turns the debug text on for entities whose name or class is on the list
void CNotifyManager::OnEntityCreated(CEntityInstance* pEntity) {
    CEntityDebugGameSystem* pDebugSystem = g_pEntityDebugGameSystem;
    if (g_pApplication->GetRunMode() == 2)
        return;
    if (pDebugSystem->m_StickyTextNames.Count() > 0 && pEntity) {
        for (int i = 0; i < pDebugSystem->m_StickyTextNames.Count(); ++i) {
            if (static_cast<const CEntityIdentityWildcard*>(pEntity->m_pEntity)->BMatchesName(pDebugSystem->m_StickyTextNames[i].Get()) ||
                static_cast<const CEntityIdentityWildcard*>(pEntity->m_pEntity)->BMatchesClassName(pDebugSystem->m_StickyTextNames[i].Get())) {
                g_pEntityDebugGameSystem->AddBits(g_pEntityDebugGameSystem->m_DebugOverlays, pEntity, OVERLAY_TEXT_BIT);
                break;
            }
        }
    }
}
