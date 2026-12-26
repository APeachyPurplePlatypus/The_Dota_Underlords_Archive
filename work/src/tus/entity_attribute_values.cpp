// The attributes of an entity, read by their token: server.dll:0x435d70 (289 B), 0x436060 (307 B), 0x436310 (333 B) and
// 0x435c00 (249 B). Callers: the script functions of entity_script_attributes.cpp, str "ScriptHasAttribute",
// "ScriptGetAttributeIntValue", "ScriptGetAttributeFloatValue", "ScriptDeleteAttribute".
// src: str of the callers. guess: names and the free function form, as there. Area by symbol (CUtlStringToken): tier1 flags.
#include <intrin.h>
#include "source2/entity_common.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/saverestore_ops_p20.h"

// guess: names. A key is the low 27 bits of the token and the type of the value above them.
enum : uint32_t {
    ATTRIBUTE_KEY_TOKEN_MASK = 0x07ffffff,
    ATTRIBUTE_KEY_TYPE_MASK = 0x78000000,
    ATTRIBUTE_KEY_TYPE_INT = 0u << 27,
    ATTRIBUTE_KEY_TYPE_FLOAT = 1u << 27,
    ATTRIBUTE_KEY_TYPE_BOOL = 2u << 27,
    ATTRIBUTE_KEY_IN_TABLE = 1u << 31, // the value is the offset of the real one in the table of the dictionary
};

static inline CAttributeDict* AttributesOf(CEntityInstance* pEntity) {
    CAttrDictEntityOwner* pOwner = reinterpret_cast<CAttrDictEntityOwner*>(pEntity->m_pEntity);
    if (!pOwner->m_pAttrDict)
        pOwner->m_pAttrDict = new CAttributeDict();
    return pOwner->m_pAttrDict;
}

// The entry with the token of the key, whatever the type of its value. guess: name
static inline AttrDictEntry_t* FindAttribute(CAttributeDictList& list, uint32_t nKey) {
    int nMask = list.m_nBlockCapacity - 1;
    int nFirst = nMask & nKey & ATTRIBUTE_KEY_TOKEN_MASK;
    for (AttrDictBlock_t* pBlock = list.m_pHead; pBlock; pBlock = pBlock->m_pNext) {
        int i = nFirst;
        do {
            AttrDictEntry_t& entry = pBlock->m_aItems[i];
            if (((entry.m_nKey ^ nKey) & ATTRIBUTE_KEY_TOKEN_MASK) == 0)
                return &entry;
            if (entry.m_nKey == list.m_nEmptyKey) {
                if (!pBlock->m_pNext)
                    return nullptr;
                break;
            }
            i = (i + 1) & nMask;
        } while (i != nFirst);
    }
    return nullptr;
}

template <class T>
union AttributeValue_t { // guess: name. The value of an attribute, stored as its bits.
    T m_value;
    int m_nValue;
    float m_flValue;
    uint32_t m_nBits;
};

// guess: names. The dictionaries of the chain are searched in turn (the first member of a dictionary is the next one).
// An entry with an unknown type of value is looked up again without end, as in the shipped code.
template <class T>
static inline T GetAttributeValue(CAttributeDict* pAttributes, uint32_t nKey, T defaultValue, bool* pbMissing) {
    CAttributeDict* pDict = pAttributes;
    while (pDict) {
        const AttrDictEntry_t* pEntry = FindAttribute(pDict->m_List, nKey);
        if (!pEntry) {
            pDict = pDict->m_pNext;
            if (pbMissing)
                *pbMissing = true;
            continue;
        }
        if (pbMissing)
            *pbMissing = false;
        uint32_t nEntryKey = pEntry->m_nKey;
        AttributeValue_t<T> value;
        value.m_nBits = pEntry->m_nValue;
        if (nEntryKey & ATTRIBUTE_KEY_IN_TABLE)
            return *reinterpret_cast<const T*>(pAttributes->m_nTailState + value.m_nBits);
        if (nEntryKey == nKey)
            return value.m_value;
        switch (nEntryKey & ~ATTRIBUTE_KEY_TOKEN_MASK) {
        case ATTRIBUTE_KEY_TYPE_INT:
        case ATTRIBUTE_KEY_TYPE_BOOL:
            return static_cast<T>(value.m_nValue);
        case ATTRIBUTE_KEY_TYPE_FLOAT:
            return static_cast<T>(value.m_flValue);
        }
        if (pbMissing)
            *pbMissing = true;
    }
    return defaultValue;
}

static inline uint32_t AttributeKey(CUtlStringToken name, uint32_t nType) {
    return (name.m_nHashCode & ATTRIBUTE_KEY_TOKEN_MASK) | nType;
}

bool EntityHasAttribute(CEntityInstance* pEntity, CUtlStringToken name) {
    bool bMissing;
    GetAttributeValue<int>(AttributesOf(pEntity), AttributeKey(name, ATTRIBUTE_KEY_TYPE_INT), 0, &bMissing);
    return !bMissing;
}

int EntityGetAttributeIntValue(CEntityInstance* pEntity, CUtlStringToken name, int nDefault) {
    return GetAttributeValue<int>(AttributesOf(pEntity), AttributeKey(name, ATTRIBUTE_KEY_TYPE_INT), nDefault, nullptr);
}

float EntityGetAttributeFloatValue(CEntityInstance* pEntity, CUtlStringToken name, float flDefault) {
    return GetAttributeValue<float>(AttributesOf(pEntity), AttributeKey(name, ATTRIBUTE_KEY_TYPE_FLOAT), flDefault, nullptr);
}

void EntityDeleteAttribute(CEntityInstance* pEntity, CUtlStringToken name) {
    CAttributeDictList& attributes = AttributesOf(pEntity)->m_List;
    AttrDictEntry_t* pEntry = FindAttribute(attributes, name.m_nHashCode);
    if (pEntry)
        // volatile: parameter type of the compiler intrinsic; lock cmpxchg at server.dll:0x435ce8
        _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&pEntry->m_nKey), attributes.m_nDeletedKey, pEntry->m_nKey);
}
