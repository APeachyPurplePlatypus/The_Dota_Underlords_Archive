// src: RTTI (.?AVCPrecacheGameSystem@@, .?AVCGameNetworkStringTables@@);
//      disasm server.dll:0x915950 / client.dll:0x87e150 (284 B, 3 ch x2),
//             server.dll:0x75b870 (177 B, 3 ch), client.dll:0x71b7f0 (244 B, 3 ch).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/precache_network_tables_g12.h"

void CPrecacheGameSystem::Shutdown() { // src: server.dll:0x915950, client.dll:0x87e150 (284 B, 3 ch x2)
    if (m_nListCount > 0) {
        uint16_t i = 0;
        while (true) {
            CPrecacheStringList* pList = m_ppLists[i];
            if (pList) {
                delete pList;
            }
            ++i;
            if (i >= m_nListCount || i == 0xffff) {
                break;
            }
        }
    }
    m_nListCount = 0;
    m_Map.RemoveAll();
}

bool CGameNetworkStringTables::Init() { // src: server.dll:0x75b690, client.dll:0x71b610 (475 B, 6 ch x2)
    m_bInitialized = true;
    CNetworkStringTableDescVector vecDescs;
    g_pStringTableRegistrationHost->BuildNetworkStringTableDescs(&vecDescs);
    m_Tables.CopyArray(vecDescs.m_Memory.m_pMemory, vecDescs.m_Size);
    return true;
}

void CGameNetworkStringTables::CreateStringTables() { // src: server.dll:0x75b870 (177 B, 3 ch)
    for (int i = 0; i < m_Tables.m_Size; ++i) {
        CNetworkStringTableDesc& desc = m_Tables.m_Memory.m_pMemory[i];
        INetworkStringTable* pTable = g_pNetworkStringTableContainer->CreateStringTable(
            desc.GetName(),
            desc.m_nUserDataFixedSize,
            desc.m_nUserDataSizeBits,
            desc.m_nFlags);
        if (desc.m_ppTableOut) {
            *desc.m_ppTableOut = pTable;
        }
        if (desc.m_InstalledCallback.m_pObject || desc.m_InstalledCallback.m_pMethod) {
            desc.m_InstalledCallback.m_pMethod(desc.m_InstalledCallback.m_pObject, desc.GetName(), pTable);
        }
    }
}

void CGameNetworkStringTables::InstallStringTables(bool bReload) { // src: client.dll:0x71b7f0 (244 B, 3 ch)
    for (int i = 0; i < m_Tables.m_Size; ++i) {
        CNetworkStringTableDesc* pTables = m_Tables.m_Memory.m_pMemory;
        INetworkStringTable* pTable = g_pNetworkStringTableContainer->FindTable(pTables[i].GetName());
        if (pTables[i].m_ppTableOut) {
            *pTables[i].m_ppTableOut = pTable;
        }
        if (pTable) {
            pTable->SetStringChangedCallback(pTables[i].m_ChangedCallback, bReload);
            pTable->SetAllowClientSideAddString(((pTables[i].m_nFlags >> 1) & 1u) != 0);
            if (pTables[i].m_InstalledCallback.m_pObject || pTables[i].m_InstalledCallback.m_pMethod) {
                pTables[i].m_InstalledCallback.m_pMethod(pTables[i].m_InstalledCallback.m_pObject, pTables[i].GetName(), pTable);
            }
        }
    }
}
