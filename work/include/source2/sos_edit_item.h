#pragma once
// src: schema (work/schemas/server.dll.json & client.dll.json: SosEditItemInfo_t, sizeof 0x30);
//      RTTI (.?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@USosEditItemInfo_t@@V?$CUtlMemory@USosEditItemInfo_t@@H@@@@@@);
//      disasm server.dll:0x6d9920 / client.dll:0x5bc030 (426 B x2).
// Standalone Source 2 SosEditItemInfo_t & CSchemaUtlVectorManipulator header
// (reads tier1/utlvector.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "tier1/utlvector.h"

struct CSosUtlString {
    char* m_pString;

    CSosUtlString() : m_pString(nullptr) {}
    ~CSosUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    CSosUtlString& operator=(const CSosUtlString& other);
    void Purge();
};
static_assert(sizeof(CSosUtlString) == 0x08, "CSosUtlString size");

struct SosEditItemInfo_t {
    uint32_t itemType;           // +0x00 (schema: itemType)
    CSosUtlString itemName;      // +0x08 (schema: itemName)
    CSosUtlString itemTypeName;  // +0x10 (schema: itemTypeName, span 16 includes +0x18)
    uint64_t m_nSubType;         // +0x18 (zero-initialized in default ctor, trivially copied)
    CSosUtlString itemKVString;  // +0x20 (schema: itemKVString)
    float itemPosX;              // +0x28 (schema: itemPos.x)
    float itemPosY;              // +0x2c (schema: itemPos.y)

    SosEditItemInfo_t() {
        m_nSubType = 0;
    }
};
static_assert(offsetof(SosEditItemInfo_t, itemName) == 0x08, "SosEditItemInfo_t::itemName");
static_assert(offsetof(SosEditItemInfo_t, itemTypeName) == 0x10, "SosEditItemInfo_t::itemTypeName");
static_assert(offsetof(SosEditItemInfo_t, m_nSubType) == 0x18, "SosEditItemInfo_t::m_nSubType");
static_assert(offsetof(SosEditItemInfo_t, itemKVString) == 0x20, "SosEditItemInfo_t::itemKVString");
static_assert(offsetof(SosEditItemInfo_t, itemPosX) == 0x28, "SosEditItemInfo_t::itemPosX");
static_assert(sizeof(SosEditItemInfo_t) == 0x30, "SosEditItemInfo_t size");

template <typename TVector>
class CSchemaUtlVectorManipulator {
public:
    virtual void SwapElements(void* pVec, int i, int j);
};
