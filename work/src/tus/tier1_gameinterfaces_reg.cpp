// src: src/game/gameinterfaces/gameinterfaces.cpp (`host.dll:0x27b630`, `0x27b680`, `0x27b6d0`, `0x27b720`, `0x27be30` — 3-DLL shared)
// Reconstructed Source 2 Translation Unit: tier1/gameinterfaces_reg.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include <malloc.h>
#include "../../include/source2/tier1/tier1_appinterfaces.h"

void RegisterAllGameInterfaceNodesB() { // src: host.dll:0x27b630 (71B x3)
    for (GameInterfaceRegNodeB_t* p = g_pGameInterfaceNodeB; p != nullptr; p = p->m_pNext) {
        g_pGameInterfaceRegistry->RegisterTypeB(p->m_pArg1, p->m_pArg2, p->m_pArg3);
    }
}

void UnregisterAllGameInterfaceNodesB() { // src: host.dll:0x27b680 (71B x3)
    for (GameInterfaceRegNodeB_t* p = g_pGameInterfaceNodeB; p != nullptr; p = p->m_pNext) {
        g_pGameInterfaceRegistry->UnregisterTypeB(p->m_pArg1, p->m_pArg2, p->m_pArg3);
    }
}

void RegisterAllGameInterfaceNodesA() { // src: host.dll:0x27b6d0 (67B x3)
    for (GameInterfaceRegNodeA_t* p = g_pGameInterfaceNodeA; p != nullptr; p = p->m_pNext) {
        g_pGameInterfaceRegistry->RegisterTypeA(p->m_pArg1, p->m_pArg2);
    }
}

void UnregisterAllGameInterfaceNodesA() { // src: host.dll:0x27b720 (67B x3)
    for (GameInterfaceRegNodeA_t* p = g_pGameInterfaceNodeA; p != nullptr; p = p->m_pNext) {
        g_pGameInterfaceRegistry->UnregisterTypeA(p->m_pArg1, p->m_pArg2);
    }
}

void RunSortedAppInitList() { // src: host.dll:0x27be30 (316B x3)
    int nCount = g_nAppInitCount;
    if (nCount == 0) {
        return;
    }
    uintptr_t pRaw = reinterpret_cast<uintptr_t>(_alloca(((static_cast<size_t>(nCount) * sizeof(IAppInitItem*)) + 31) & ~static_cast<size_t>(15)));
    IAppInitItem** ppItems = reinterpret_cast<IAppInitItem**>((pRaw + 16) & ~static_cast<uintptr_t>(15));
    IAppInitItem* pCur = g_pAppInitList;
    for (int i = 0; i < nCount; ++i) {
        ppItems[i] = pCur;
        pCur = pCur->m_pNext;
    }
    V_qsort_s(ppItems, static_cast<size_t>(nCount), sizeof(IAppInitItem*), CompareAppInitItems, nullptr);
    g_nAppInitCount = 0;
    g_pAppInitList = nullptr;
    for (int i = 0; i < nCount; ++i) {
        IAppInitItem* pItem = ppItems[i];
        if (pItem->Init() == 1) {
            pItem->m_pNext = g_pAppInitList;
            g_pAppInitList = pItem;
            pItem->m_nOrder = g_nAppInitCount++;
        }
    }
}
