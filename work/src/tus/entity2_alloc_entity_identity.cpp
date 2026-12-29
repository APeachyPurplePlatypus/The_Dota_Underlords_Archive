// src: public Source 2 SDK entity2/concreteentitylist.h (CConcreteEntityList::AllocEntityIdentity);
//      callees: CConcreteEntityList::AllocEntityChunk (server.dll:0xb1f9a0, client.dll:0xa4da80),
//               CEntityIdentity::CEntityIdentity (server.dll:0xb1bf70, client.dll:0xa4a570),
//               operator new (server.dll:0x993470, client.dll:0x8d90d0);
//      server.dll:0xb1f570 (1,061 B), client.dll:0xa4d650 (1,061 B).
// Canonical recipe: tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/entity_handle_parts.h"
#include "source2/entityindex.h"

struct V_uuid_t {
    uint64_t m_nLow;
    uint64_t m_nHigh;
};
static_assert(sizeof(V_uuid_t) == 0x10, "V_uuid_t size");

// src: server.dll:0xb1bf70, client.dll:0xa4a570 (CEntityIdentity::CEntityIdentity)
extern CEntityIdentity* ConstructEntityIdentity(CEntityIdentity* pMem);

static inline CEntityIdentity* GetEntityIdentity(const CConcreteEntityList* pList, int nIndex) {
    int nChunk = nIndex >> 9;
    if (static_cast<uint32_t>(nChunk) <= 0x3Fu) {
        CEntityIdentity* pChunk = pList->m_pIdentityChunks[nChunk];
        if (pChunk)
            return &pChunk[nIndex & 0x1FFu];
    }
    return nullptr;
}

static inline void RemoveFromIdentityList(CConcreteEntityList::CList& list, CEntityIdentity* pIdentity) {
    if (pIdentity->m_pPrev == pIdentity)
        return;
    if (pIdentity->m_pPrev)
        pIdentity->m_pPrev->m_pNext = pIdentity->m_pNext;
    else
        list.m_pHead = pIdentity->m_pNext;
    if (pIdentity->m_pNext)
        pIdentity->m_pNext->m_pPrev = pIdentity->m_pPrev;
    else
        list.m_pTail = pIdentity->m_pPrev;
    pIdentity->m_pPrev = pIdentity;
    pIdentity->m_pNext = pIdentity;
}

static inline void InsertBeforeInIdentityList(CConcreteEntityList::CList& list, CEntityIdentity* pBefore, CEntityIdentity* pIdentity) {
    RemoveFromIdentityList(list, pIdentity);
    pIdentity->m_pNext = pBefore;
    if (!pBefore) {
        pIdentity->m_pPrev = list.m_pTail;
        list.m_pTail = pIdentity;
    } else {
        pIdentity->m_pPrev = pBefore->m_pPrev;
        pBefore->m_pPrev = pIdentity;
    }
    if (!pIdentity->m_pPrev)
        list.m_pHead = pIdentity;
    else
        pIdentity->m_pPrev->m_pNext = pIdentity;
}

static inline int FindIdentityIndex(const CConcreteEntityList* pList, const CEntityIdentity* pIdentity) {
    CEntityIdentity* const* pNonNet = &pList->m_pIdentityChunks[MAX_ENTITY_LISTS / 2];
    for (int i = 0; i < MAX_ENTITY_LISTS / 2; ++i, ++pNonNet) {
        bool bEmpty = true;
        CEntityIdentity* pNetChunk = *(pNonNet - MAX_ENTITY_LISTS / 2);
        if (pNetChunk) {
            bEmpty = false;
            if (pIdentity >= pNetChunk && pIdentity < pNetChunk + MAX_ENTITIES_IN_LIST && pIdentity->m_pId) {
                int nIdx = static_cast<int>(pIdentity - pNetChunk) + i * MAX_ENTITIES_IN_LIST;
                if (nIdx >= 0)
                    return nIdx;
            }
        }
        CEntityIdentity* pNonNetChunk = *pNonNet;
        if (!pNonNetChunk) {
            if (bEmpty)
                return -1;
        } else {
            if (pIdentity >= pNonNetChunk && pIdentity < pNonNetChunk + MAX_ENTITIES_IN_LIST && pIdentity->m_pId) {
                int nIdx = static_cast<int>(pIdentity - pNonNetChunk) + (i + MAX_ENTITY_LISTS / 2) * MAX_ENTITIES_IN_LIST;
                if (nIdx >= 0)
                    return nIdx;
            }
        }
    }
    return -1;
}

static inline CEntityIdentity* LookupEntityByIndex(const CConcreteEntityList* pList, int nIndex) {
    int nChunk = nIndex >> 9;
    if (static_cast<uint32_t>(nChunk) <= 0x3Fu) {
        CEntityIdentity* pChunk = pList->m_pIdentityChunks[nChunk];
        if (pChunk) {
            CEntityIdentity* pIdentity = &pChunk[nIndex & 0x1FFu];
            if (pIdentity && static_cast<int>(pIdentity->m_EHandle & CBaseHandle::ENT_ENTRY_MASK) == nIndex)
                return pIdentity;
        }
    }
    return nullptr;
}

// src: guess - CConcreteEntityList::AllocEntityIdentity (server.dll:0xb1f570, client.dll:0xa4d650)
CEntityIdentity* AllocEntityIdentity(
    CConcreteEntityList* pList,
    bool bNetworkable,
    CEntityIndex nForceEdictIndexParam,
    int nForceSerialNumber,
    bool bIsolated,
    bool bAnonymous) {
    int nForceEdictIndex = nForceEdictIndexParam.Get();
    CEntityIdentity* pIdentity = nullptr;
    if ((!bAnonymous) & (!bIsolated)) {
        if (bNetworkable) {
            if (nForceEdictIndex != -1) {
                if (nForceEdictIndex < 0 || nForceEdictIndex >= static_cast<int>(pList->m_nNetworkableEntityLimit))
                    return nullptr;
                while (!pList->m_pIdentityChunks[nForceEdictIndex >> 9]) {
                    pList->AllocEntityChunk(true);
                }
                if (LookupEntityByIndex(pList, nForceEdictIndex))
                    return nullptr;
                pIdentity = GetEntityIdentity(pList, nForceEdictIndex);
            } else {
                pIdentity = pList->m_freeNetworkableList.m_pHead;
                if (!pIdentity) {
                    pList->AllocEntityChunk(bNetworkable);
                    pIdentity = pList->m_freeNetworkableList.m_pHead;
                }
            }
            RemoveFromIdentityList(pList->m_freeNetworkableList, pIdentity);
        } else {
            pIdentity = pList->m_freeNonNetworkableList.m_pHead;
            if (!pIdentity) {
                pList->AllocEntityChunk(false);
                pIdentity = pList->m_freeNonNetworkableList.m_pHead;
            }
            RemoveFromIdentityList(pList->m_freeNonNetworkableList, pIdentity);
        }

        int nIndex = FindIdentityIndex(pList, pIdentity);
        if (nIndex != -1) {
            CEntityIdentity* pSlot = GetEntityIdentity(pList, nIndex);
            if (pSlot) {
                reinterpret_cast<EntityHandleParts_t&>(pSlot->m_EHandle).m_Parts.m_EntityIndex = nIndex;
            }
        }
        if (nIndex < static_cast<int>(pList->m_nNetworkableEntityLimit)) {
            pList->m_PVSBits.Set(nIndex);
        }
        InsertBeforeInIdentityList(pList->m_usedList, pList->m_pFirstActiveEntity, pIdentity);
        if (nForceSerialNumber != -1) {
            reinterpret_cast<EntityHandleParts_t&>(pIdentity->m_EHandle).m_Parts.m_Serial = nForceSerialNumber;
        }
    } else {
        CEntityIdentity* pRaw = static_cast<CEntityIdentity*>(::operator new(sizeof(CEntityIdentity)));
        pIdentity = pRaw ? ConstructEntityIdentity(pRaw) : nullptr;
        pIdentity->m_EHandle = CBaseHandle::INVALID_EHANDLE_INDEX;
        pIdentity->m_pId = new V_uuid_t;
        if (bIsolated)
            pIdentity->m_flags |= 0x800u;
        if (bAnonymous)
            pIdentity->m_flags |= 0x4000u;
        if (bNetworkable) {
            pIdentity->m_flags |= 0x40u;
            if (nForceEdictIndex != -1) {
                reinterpret_cast<EntityHandleParts_t&>(pIdentity->m_EHandle).m_Parts.m_EntityIndex = nForceEdictIndex;
                if (nForceSerialNumber != -1) {
                    reinterpret_cast<EntityHandleParts_t&>(pIdentity->m_EHandle).m_Parts.m_Serial = nForceSerialNumber;
                }
            }
        }
    }
    return pIdentity;
}
