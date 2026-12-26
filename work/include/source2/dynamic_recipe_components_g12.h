#pragma once
// src: RTTI (.?AVCDynamicRecipeComponentSpecificItem@CEconTool_ItemDynamicRecipe@@ in server.dll & client.dll);
//      disasm server.dll:0x9c3430 / client.dll:0x91b810 (488 B, 7 ch x2);
//      reads frozen source2/tier1/utlvector.h read-only.
// Canonical Source 2 CDynamicRecipeComponentSpecificItem header.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3_textparser.h"
#include "source2/tier1/utlvector.h"

struct CRecipeComponentString {
    char* m_pString; // +0x00

    CRecipeComponentString() : m_pString(nullptr) {}
    CRecipeComponentString(const CRecipeComponentString& other) : m_pString(nullptr) {
        Assign(other.Get());
    }

    void Set(const char* pszText);    // src: server.dll:0xbdcec0, client.dll:0xaf4a10
    void Assign(const char* pszText); // src: server.dll:0xbddc80, client.dll:0xaf57d0
    void Purge();                     // src: server.dll:0xbdd1b0, client.dll:0xaf4d00

    // noinline: matches inlined ~CUtlString inside CDynamicRecipeComponentSpecificItem::BVerifyItemName
    __forceinline ~CRecipeComponentString() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
};
static_assert(sizeof(CRecipeComponentString) == 0x08, "CRecipeComponentString size");

struct CRecipeItemDefRef {
    virtual const uint32_t* GetDefIndex(uint32_t* pOut) const = 0; // slot 0 (+0x00)
};

struct CRecipeItemSchemaLookup {
    CRecipeItemDefRef* FindItemDefByName(const char* const* ppszName); // src: server.dll:0x9bc6c0, client.dll:0x914c40
};

class CRecipeItemSchemaHost {
public:
    virtual ~CRecipeItemSchemaHost() = 0; // +0x00
    CRecipeItemSchemaLookup m_Lookup;     // +0x08
};
static_assert(offsetof(CRecipeItemSchemaHost, m_Lookup) == 0x08, "CRecipeItemSchemaHost::m_Lookup");

CRecipeItemSchemaHost* GetRecipeItemSchemaHost(); // src: server.dll:0x9c05d0, client.dll:0x918ba0

class CDynamicRecipeComponentBaseFields {
public:
    virtual ~CDynamicRecipeComponentBaseFields();

    void* m_pParentRecipe;         // +0x08
    uint64_t m_nAttribFlags;       // +0x10
    uint64_t m_nMatchMask;         // +0x18
    uint64_t m_nQualityMask;       // +0x20
    uint64_t m_nRarityMask;        // +0x28
    uint64_t m_nSlotMask;          // +0x30
    uint64_t m_nMinCount;          // +0x38
    uint64_t m_nMaxCount;          // +0x40
    uint64_t m_nChance;            // +0x48
    uint64_t m_nOutputFlags;       // +0x50
    uint64_t m_nLootListRef;       // +0x58
    uint64_t m_nFilterFlags;       // +0x60
};

class CDynamicRecipeComponentSpecificItem : public CDynamicRecipeComponentBaseFields {
public:
    CRecipeComponentString m_sItemName;  // +0x68
    uint32_t m_nItemDefIndex;            // +0x70

    bool BVerifyItemName(CUtlVector<CRecipeComponentString>* pErrors); // src: server.dll:0x9c3430, client.dll:0x91b810 (488 B, 7 ch x2)
};
static_assert(offsetof(CDynamicRecipeComponentSpecificItem, m_sItemName) == 0x68, "m_sItemName");
static_assert(offsetof(CDynamicRecipeComponentSpecificItem, m_nItemDefIndex) == 0x70, "m_nItemDefIndex");
