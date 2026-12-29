// src: public Source 2 SDK entity2/entitysystem.h (CEntitySystem::FindEntityProcedural);
//      str "activator", "caller", "self", "__procedural_adopted_targetname_", "%s%s";
//      caller: CGameEntitySystem::FindEntityProcedural (server.dll:0x745680)
// server.dll:0xb267e0 (604 B), client.dll:0xa542d0 (604 B)

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stdarg.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/entity_handle_parts.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/saverestore_ops_p20.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
}

// src: server.dll:0x3c6800 (FormatToBuffer<512>)
template <int N>
void FormatToBuffer(char* pDest, const char* pFormat, ...);

// guess: names (matching work/src/tus/entity_attribute_values.cpp)
enum : uint32_t {
    ATTRIBUTE_KEY_TOKEN_MASK = 0x07ffffff,
    ATTRIBUTE_KEY_TYPE_INT = 0u << 27,
    ATTRIBUTE_KEY_TYPE_FLOAT = 1u << 27,
    ATTRIBUTE_KEY_TYPE_BOOL = 2u << 27,
    ATTRIBUTE_KEY_IN_TABLE = 1u << 31,
};

static inline CAttributeDict* AttributesOf(CEntityInstance* pEntity) {
    CAttrDictEntityOwner* pOwner = reinterpret_cast<CAttrDictEntityOwner*>(pEntity->m_pEntity);
    if (!pOwner->m_pAttrDict) {
        pOwner->m_pAttrDict = new CAttributeDict();
    }
    return pOwner->m_pAttrDict;
}

static inline AttrDictEntry_t* FindAttribute(CAttributeDictList& list, uint32_t nKey) {
    int nMask = list.m_nBlockCapacity - 1;
    int nFirst = nMask & nKey & ATTRIBUTE_KEY_TOKEN_MASK;
    for (AttrDictBlock_t* pBlock = list.m_pHead; pBlock; pBlock = pBlock->m_pNext) {
        int i = nFirst;
        do {
            AttrDictEntry_t& entry = pBlock->m_aItems[i];
            if (((entry.m_nKey ^ nKey) & ATTRIBUTE_KEY_TOKEN_MASK) == 0) {
                return &entry;
            }
            if (entry.m_nKey == list.m_nEmptyKey) {
                if (!pBlock->m_pNext) {
                    return nullptr;
                }
                break;
            }
            i = (i + 1) & nMask;
        } while (i != nFirst);
    }
    return nullptr;
}

template <class T>
union AttributeValue_t {
    T m_value;
    int m_nValue;
    float m_flValue;
    uint32_t m_nBits;
};

template <class T>
static inline T GetAttributeValue(CAttributeDict* pAttributes, uint32_t nKey, T defaultValue, bool* pbMissing) {
    CAttributeDict* pDict = pAttributes;
    while (pDict) {
        const AttrDictEntry_t* pEntry = FindAttribute(pDict->m_List, nKey);
        if (!pEntry) {
            pDict = pDict->m_pNext;
            if (pbMissing) {
                *pbMissing = true;
            }
            continue;
        }
        if (pbMissing) {
            *pbMissing = false;
        }
        uint32_t nEntryKey = pEntry->m_nKey;
        AttributeValue_t<T> value;
        value.m_nBits = pEntry->m_nValue;
        if (nEntryKey & ATTRIBUTE_KEY_IN_TABLE) {
            return *reinterpret_cast<const T*>(pAttributes->m_nTailState + value.m_nBits);
        }
        if (nEntryKey == nKey) {
            return value.m_value;
        }
        switch (nEntryKey & ~ATTRIBUTE_KEY_TOKEN_MASK) {
        case ATTRIBUTE_KEY_TYPE_INT:
        case ATTRIBUTE_KEY_TYPE_BOOL:
            return static_cast<T>(value.m_nValue);
        case ATTRIBUTE_KEY_TYPE_FLOAT:
            return static_cast<T>(value.m_flValue);
        }
        if (pbMissing) {
            *pbMissing = true;
        }
    }
    return defaultValue;
}

static inline CEntityInstance* InstanceFromHandle(const CEntityHandle& hEntity) {
    if (hEntity.m_Index == CEntityHandle::INVALID_EHANDLE_INDEX || hEntity.m_Index == 0xFFFFFFFEu) {
        return nullptr;
    }
    int nEntry = EntityHandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nEntry / 512];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index) {
        return nullptr;
    }
    return reinterpret_cast<CEntityInstance*>(pIdentity->m_pInstance);
}

CEntityInstance* CEntitySystem::FindEntityProcedural(
    const char* szName,
    CEntityInstance* pSearchingEntity,
    CEntityInstance* pActivator,
    CEntityInstance* pCaller)
{
    if (!szName || szName[0] != '!') {
        return nullptr;
    }

    const char* pszProcedural = szName + 1;
    if (V_stricmp_fast(pszProcedural, "activator") == 0) {
        return pActivator;
    }
    if (V_stricmp_fast(pszProcedural, "caller") == 0) {
        return pCaller;
    }
    if (V_stricmp_fast(pszProcedural, "self") == 0) {
        return pSearchingEntity;
    }
    if (!pSearchingEntity) {
        return nullptr;
    }

    char szAttrName[512];
    FormatToBuffer<512>(szAttrName, "%s%s", "__procedural_adopted_targetname_", pszProcedural);
    CUtlStringToken token = StringTokenOrZero(szAttrName);

    int nHandle = GetAttributeValue<int>(
        AttributesOf(pSearchingEntity),
        (token.m_nHashCode & ATTRIBUTE_KEY_TOKEN_MASK) | ATTRIBUTE_KEY_TYPE_INT,
        0,
        nullptr);

    if (nHandle == 0) {
        return nullptr;
    }

    CEntityHandle hEnt(static_cast<uint32_t>(nHandle));
    if (!hEnt.IsValid()) {
        return nullptr;
    }
    return InstanceFromHandle(hEnt);
}
