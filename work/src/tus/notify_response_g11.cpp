// src: RTTI (.?AVCNotifyManager@@ in server.dll & client.dll);
//      disasm server.dll:0x3f4d10 / client.dll:0x2b5920 (AddListener, 287 B / 6ch x 2 = 12 open rows),
//             server.dll:0x3f4eb0 / client.dll:0x2b5ac0 (NotifyEntityDestroyed, 232 B / 7ch x 2 = 14 open rows),
//             server.dll:0x3f5240 / client.dll:0x2b5e50 (ReportEvent, 138 B / 5ch x 2 = 10 open rows, exact-refs).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define SOURCE2_UTLSYMBOLLARGE_LEGACY_AGGREGATE 1 // legacy: CUtlSymbolLarge locals filled through out-parameters (work/notes/legacy-header-users.md)
#include "source2/notify_response_g11.h"

static inline bool EntityHasEFlag(int32_t iEFlags, int32_t nFlagMask) {
    return (iEFlags & nFlagMask) != 0;
}

void CNotifyManager::AddListener(INotifyEventListener* pListener, CBaseEntity* pTarget) {
    int32_t nCount = m_Listeners.Count();
    for (int32_t i = 0; i < nCount; ++i) {
        if (m_Listeners[i].m_pListener == pListener && m_Listeners[i].m_pTarget == pTarget) {
            return;
        }
    }
    if (pTarget) {
        pTarget->m_iEFlags |= 0x40;
    }
    CNotifyEntry& entry = m_Listeners[m_Listeners.AddToTail()];
    entry.m_pListener = pListener;
    entry.m_pTarget = pTarget;
}

void CNotifyManager::AddListener(INotifyEventListener* pListener, C_BaseEntity* pTarget) {
    int32_t nCount = m_Listeners.Count();
    for (int32_t i = 0; i < nCount; ++i) {
        if (m_Listeners[i].m_pListener == pListener && m_Listeners[i].m_pTarget == pTarget) {
            return;
        }
    }
    if (pTarget) {
        pTarget->m_iEFlags |= 0x40;
    }
    CNotifyEntry& entry = m_Listeners[m_Listeners.AddToTail()];
    entry.m_pListener = pListener;
    entry.m_pTarget = pTarget;
}

void CNotifyManager::NotifyEntityDestroyed(CBaseEntity* pEntity, void* pUnused) {
    (void)pUnused;
    if (pEntity && !EntityHasEFlag(pEntity->m_iEFlags, 0x40)) {
        return;
    }
    int32_t nCount = m_Listeners.Count();
    if (nCount == 0) {
        return;
    }
    CVariant var;
    CUtlSymbolLarge symInput;
    g_pNotifyEntitySystem->GetDestroyedInputName(&symInput);
    if (symInput.m_pString) {
        for (int32_t i = 0; i < nCount; ++i) {
            CNotifyEntry& entry = m_Listeners[i];
            if (entry.m_pTarget == pEntity) {
                INotifyEventListener* pListener = entry.m_pListener;
                DispatchNotifyEntityInput(
                    pListener->m_pEntity,
                    CUtlSymbolLarge{symInput.m_pString},
                    pEntity,
                    pEntity,
                    &var,
                    0);
            }
        }
    }
}

void CNotifyManager::NotifyEntityDestroyed(C_BaseEntity* pEntity, void* pUnused) {
    (void)pUnused;
    if (pEntity && !EntityHasEFlag(pEntity->m_iEFlags, 0x40)) {
        return;
    }
    int32_t nCount = m_Listeners.Count();
    if (nCount == 0) {
        return;
    }
    CVariant var;
    CUtlSymbolLarge symInput;
    g_pNotifyEntitySystem->GetDestroyedInputName(&symInput);
    if (symInput.m_pString) {
        for (int32_t i = 0; i < nCount; ++i) {
            CNotifyEntry& entry = m_Listeners[i];
            if (entry.m_pTarget == pEntity) {
                INotifyEventListener* pListener = entry.m_pListener;
                DispatchNotifyEntityInput(
                    pListener->m_pEntity,
                    CUtlSymbolLarge{symInput.m_pString},
                    pEntity,
                    pEntity,
                    &var,
                    0);
            }
        }
    }
}

void CNotifyManager::ReportEvent(CBaseEntity* pEntity, int32_t nEvent, void* pData) {
    if (pEntity && !EntityHasEFlag(pEntity->m_iEFlags, 0x40)) {
        return;
    }
    for (int32_t i = 0; i < m_Listeners.Count(); ++i) {
        CNotifyEntry& entry = m_Listeners[i];
        if (entry.m_pTarget == pEntity) {
            if (entry.m_pListener) {
                entry.m_pListener->OnNotifyEvent(pEntity, nEvent, pData);
            }
        }
    }
}

void CNotifyManager::ReportEvent(C_BaseEntity* pEntity, int32_t nEvent, void* pData) {
    if (pEntity && !EntityHasEFlag(pEntity->m_iEFlags, 0x40)) {
        return;
    }
    for (int32_t i = 0; i < m_Listeners.Count(); ++i) {
        CNotifyEntry& entry = m_Listeners[i];
        if (entry.m_pTarget == pEntity) {
            INotifyClientEventListener* pListener =
                static_cast<INotifyClientEventListener*>(static_cast<void*>(entry.m_pListener));
            if (pListener) {
                pListener->OnNotifyEvent(pEntity, nEvent, pData);
            }
        }
    }
}
