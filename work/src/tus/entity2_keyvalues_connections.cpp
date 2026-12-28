// Entity keyvalues connection append, entry removal, and field-table key lookup.
// src: server.dll:0xb36910 / client.dll:0xa61d60 (744 B x2, 7 chunks, CEntityKeyValuesOps::AddConnection)
//      server.dll:0xb383f0 / client.dll:0xa62ad0 (260 B x2, 4 chunks, CEntityKeyValuesOps::RemoveKeyAtIndex)
//      server.dll:0xb32a20 / client.dll:0xa60330 (587 B x2, 1 chunk, CEntityKeyValuesUnserializer::FindKeyValueField;
//      str "CUtlSymbolLarge", "CEntityHandle", " [procedural] ", " [removed w REMOVED_KEYFIELD] ",
//      "\tRead %s\t%s%s%s,\tOffs 0x%04x\n", imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log)
// Canonical recipe: tier1 --toolset 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/entity_kv_ops_p27.h"
#include "source2/simd_token_map.h"
#include "source2/tier1/convar.h"

// One connection record appended to CEntityKeyValues::m_vecValuePool (same 0x30-byte slot size as CEntityKeyValueSlot).
// guess: struct and member names; layout from server.dll:0xb36910.
struct EntityKVConnection_t {
    char* m_pOutputName;    // +0x00
    int32_t m_nTargetType;  // +0x08
    char* m_pTargetName;    // +0x10
    char* m_pInputName;     // +0x18
    char* m_pOverrideParam; // +0x20
    float m_flDelay;        // +0x28
    int32_t m_nTimesToFire; // +0x2c
};
static_assert(sizeof(EntityKVConnection_t) == sizeof(CEntityKeyValueSlot), "EntityKVConnection_t size");

void CEntityKeyValuesOps::AddConnection(const char* pszOutputName, int32_t nTargetType, const char* pszTargetName,
                                        const char* pszInputName, const char* pszOverrideParam, int32_t nTimesToFire,
                                        float flDelay) {
    if (m_nLockCount > 0) {
        return;
    }

    const char* pszOut = pszOutputName ? pszOutputName : "";
    const char* pszTarget = pszTargetName ? pszTargetName : "";
    const char* pszInput = pszInputName ? pszInputName : "";
    const char* pszParam = pszOverrideParam ? pszOverrideParam : "";

    EntityKVConnection_t conn;
    int32_t nLen;

    nLen = static_cast<int32_t>(strlen(pszOut)) + 1;
    conn.m_pOutputName = g_pEntityKVStringArena->AllocAligned(nLen, (nLen >= 16) ? 16 : 8);
    memcpy(conn.m_pOutputName, pszOut, static_cast<int32_t>(strlen(pszOut)) + 1);

    conn.m_nTargetType = nTargetType;

    nLen = static_cast<int32_t>(strlen(pszTarget)) + 1;
    conn.m_pTargetName = g_pEntityKVStringArena->AllocAligned(nLen, (nLen >= 16) ? 16 : 8);
    memcpy(conn.m_pTargetName, pszTarget, static_cast<int32_t>(strlen(pszTarget)) + 1);

    nLen = static_cast<int32_t>(strlen(pszInput)) + 1;
    conn.m_pInputName = g_pEntityKVStringArena->AllocAligned(nLen, (nLen >= 16) ? 16 : 8);
    memcpy(conn.m_pInputName, pszInput, static_cast<int32_t>(strlen(pszInput)) + 1);

    nLen = static_cast<int32_t>(strlen(pszParam)) + 1;
    conn.m_pOverrideParam = g_pEntityKVStringArena->AllocAligned(nLen, (nLen >= 16) ? 16 : 8);
    memcpy(conn.m_pOverrideParam, pszParam, static_cast<int32_t>(strlen(pszParam)) + 1);

    conn.m_flDelay = flDelay;
    conn.m_nTimesToFire = nTimesToFire;

    CUtlVector<EntityKVConnection_t>& vecConns =
        *reinterpret_cast<CUtlVector<EntityKVConnection_t>*>(&m_vecValuePool);
    vecConns.AddToTail(conn);
}

void CEntityKeyValuesOps::RemoveKeyAtIndex(int32_t nIndex) {
    if (nIndex < 0) {
        return;
    }
    int nLast = m_Keys.Count() - 1;
    m_Keys[nIndex] = m_Keys[nLast];
    CEntityKeyValues::KeyValueInfo_t* pValues = m_Values.Base();
    pValues[nIndex] = pValues[nLast];
    m_Keys.RemoveMultipleFromTail(1);
    m_Values.RemoveMultipleFromTail(1);
}

// Lookup table mapping entity field type bytes to display names.
// src: server.dll:0x117fa60 / 0x117ccc0; guess: struct and symbol names.
struct FieldTypeNameEntry_t {
    const char* m_pszName; // +0x00
    uint8_t m_nType;       // +0x08
};
static_assert(sizeof(FieldTypeNameEntry_t) == 0x10, "FieldTypeNameEntry_t size");

extern FieldTypeNameEntry_t g_FieldTypeNameTable[]; // src: server.dll:0x117fa60
extern const char* g_pszUnknownFieldType;           // src: server.dll:0x117ccc0
extern ConVar g_ConVarDebugKeyValues;               // src: server.dll:0x12539a0 (m_pParent at +0x38 = 0x12539d8); guess: name
extern int LOG_ENTITYKEYVALUES;                     // src: server.dll:0x1253994; guess: name

struct CKeyFieldSchemaType {
    void* m_pVTable;       // +0x00
    const char* m_pszName; // +0x08
};

struct CEntityKeyFieldEntry {
    const CKeyFieldSchemaType* m_pSchemaType; // +0x00
    const char* m_pszFieldName;               // +0x08
    uint16_t m_nOffset;                       // +0x10
    uint16_t m_nArrayCount;                   // +0x12
    uint8_t m_nFieldType;                     // +0x14
    uint8_t m_nFlags;                         // +0x15
};
static_assert(sizeof(CEntityKeyFieldEntry) == 0x18, "CEntityKeyFieldEntry size");

struct CEntityKeyFieldTable;

struct CEntityKeySubTableEntry {
    uint32_t m_nOffset;             // +0x00
    CEntityKeyFieldTable* m_pTable; // +0x08
};
static_assert(sizeof(CEntityKeySubTableEntry) == 0x10, "CEntityKeySubTableEntry size");

struct CEntityKeyFieldTable {
    CEntityKeyFieldTable* m_pBaseTable;    // +0x00
    __m128i* m_pHashBlocks;                // +0x08
    CEntityKeyFieldEntry* m_pFields;       // +0x10
    void* m_pSchemaBinding;                // +0x18
    CEntityKeySubTableEntry* m_pSubTables; // +0x20
    uint16_t m_nFieldCount;                // +0x28
    uint16_t m_nHashBlockCount;            // +0x2a
    uint16_t m_nFlags;                     // +0x2c
    uint16_t m_nSubTableCount;             // +0x2e

    int FindFieldIndex(uint32_t nKeyHash) const {
        __m128i vKey = _mm_set1_epi32(static_cast<int>(nKeyHash));
        const __m128i* pBlock = m_pHashBlocks;
        for (uint16_t i = 0; i < m_nHashBlockCount; ++pBlock, ++i) {
            int nMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(vKey, *pBlock)));
            if (nMask != 0) {
                return g_nFirstSetBitOfNibble[nMask] + static_cast<int>(i) * 4;
            }
        }
        return -1;
    }
};

// guess: class and method names; caller server.dll:0xb33f91 forwards its object in rcx without dereferencing it here.
class CEntityKeyValuesUnserializer {
public:
    bool FindKeyValueField(void* pObject, CEntityKeyFieldTable* pTable, CUtlStringToken key,
                           void** ppOutAddr, const CEntityKeyFieldEntry** ppOutField);
};

bool CEntityKeyValuesUnserializer::FindKeyValueField(void* pObject, CEntityKeyFieldTable* pTable, CUtlStringToken key,
                                                     void** ppOutAddr, const CEntityKeyFieldEntry** ppOutField) {
    *ppOutAddr = nullptr;
    *ppOutField = nullptr;

    int nIndex = pTable->FindFieldIndex(key.m_nHashCode);
    if (nIndex >= 0) {
        const CEntityKeyFieldEntry* pField = &pTable->m_pFields[nIndex];
        if (g_ConVarDebugKeyValues.GetBool()) {
            const char* pszType = nullptr;
            if (pField->m_pSchemaType) {
                pszType = pField->m_pSchemaType->m_pszName;
            } else {
                uint8_t nType = pField->m_nFieldType;
                switch (nType) {
                case 2:
                    pszType = "CUtlSymbolLarge";
                    break;
                case 0x0d:
                    pszType = "CEntityHandle";
                    break;
                default:
                    for (const FieldTypeNameEntry_t* p = g_FieldTypeNameTable;; ++p) {
                        if (!p->m_pszName) {
                            pszType = g_pszUnknownFieldType;
                            break;
                        }
                        if (p->m_nType == nType) {
                            pszType = p->m_pszName;
                            break;
                        }
                    }
                    break;
                }
            }
            if (LoggingSystem_IsChannelEnabled(LOG_ENTITYKEYVALUES, LS_WARNING)) {
                LoggingSystem_Log(
                    LOG_ENTITYKEYVALUES,
                    LS_WARNING,
                    "\tRead %s\t%s%s%s,\tOffs 0x%04x\n",
                    pszType,
                    pField->m_pszFieldName,
                    (pField->m_nOffset == 0xffff) ? " [procedural] " : "",
                    (pField->m_nFlags & 4) ? " [removed w REMOVED_KEYFIELD] " : "",
                    pField->m_nOffset);
            }
        }
        if (pField->m_nOffset == 0xffff || (pField->m_nFlags & 4) != 0) {
            return true;
        }
        *ppOutField = pField;
        *ppOutAddr = static_cast<uint8_t*>(pObject) + pField->m_nOffset;
        return true;
    }

    const int nSubCount = pTable->m_nSubTableCount;
    for (int i = 0; i < nSubCount; ++i) {
        const CEntityKeySubTableEntry& sub = pTable->m_pSubTables[i];
        if (FindKeyValueField(*reinterpret_cast<void**>(static_cast<uint8_t*>(pObject) + sub.m_nOffset),
                              sub.m_pTable, key, ppOutAddr, ppOutField)) {
            return true;
        }
    }

    if (pTable->m_pBaseTable && FindKeyValueField(pObject, pTable->m_pBaseTable, key, ppOutAddr, ppOutField)) {
        return true;
    }

    return false;
}
