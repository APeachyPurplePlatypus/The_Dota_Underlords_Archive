#pragma once
// src: RTTI (.?AVCEconTool_SocketChisel@@, .?AVCEconTool_SupplyCrate@@, .?AVCEconStyleInfo@@,
//            .?AV?$TSocketIterator@VCItemSocket_AssetModifier@@@@, .?AVCSchemaAttributeType_Default@@,
//            .?AV?$CAttributeIterator_GetTypedAttributeValue@VCAttribute_String@@V1@@@);
//      str `"items_per_treasure"`, `"no_dupe_loot_list_override"`;
//      disasm server.dll:0x9c0360/0x99ce40/0x297470/0x9c8b70/0x9a4080/0x296950,
//             client.dll:0x918910/0x8de6d0/0x666170/0x91ea30/0x8fc6f0/0x6b4c90.
// Source 2 Economy tools, style info, socket iterator, and attribute schema helpers (zero /d2).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "tier0_memalloc.h"
#include "econ_dynamic_recipe.h"

extern "C" {
__declspec(dllimport) float V_atofloat32(const char* pStr);
__declspec(dllimport) uint64_t V_atoui64(const char* pStr);
}

// ---- CEconTool_SocketChisel (31 B x2, exact-refs) ----
class IChiselTargetItem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual bool HasSocket(int nCount); // slot 24 (+0xc0)
};

// CEconTool_SocketChisel (with this CanApplyTo) is declared in econ_item_tools.h (i13, 2026-11-28).

// ---- CEconTool_SupplyCrate (194 B x2) ----
struct SupplyCrateKV {
    int GetInt(const char* pszKey, int nDef);
    const char* GetString(const char* pszKey, const char* pszDef, void* pA, void* pB);
};

struct SupplyCrateSymbol {
    uint64_t m_Val;
};

struct SupplyCrateSymTable {
    void AddString(SupplyCrateSymbol* pOut, const char* pszStr, int nLen);
};

extern SupplyCrateSymTable* g_pSupplyCrateSymTable;
extern bool IEconTool_SupplyCrate_BaseInit(IEconTool* pTool, SupplyCrateKV* pKV, void* pVecErrors);

class CEconTool_SupplyCrate : public IEconTool {
public:
    uint8_t m_nItemsPerTreasure;    // +0x48 (IEconTool base members now real: econ_item_tools.h)
    uint64_t m_sNoDupeLootOverride; // +0x50

    virtual bool BInitFromKV(SupplyCrateKV* pKV, int32_t* pVecErrors);
};
static_assert(offsetof(CEconTool_SupplyCrate, m_nItemsPerTreasure) == 0x48, "CEconTool_SupplyCrate::m_nItemsPerTreasure");
static_assert(offsetof(CEconTool_SupplyCrate, m_sNoDupeLootOverride) == 0x50, "CEconTool_SupplyCrate::m_sNoDupeLootOverride");

// ---- CEconStyleInfo (226 B x2, sizeof == 0x80) ----
struct EconStyleSubObj {
    uint8_t m_OpaqueSub[0x38]; // RULE-EXCEPTION: filler-member, opaque style sub-object destroyed out of line (sizeof 0x38)
    ~EconStyleSubObj();
};
static_assert(sizeof(EconStyleSubObj) == 0x38, "EconStyleSubObj size");

struct EconStyleVec {
    int32_t m_Size;
    CRecipeUtlMemory<uint32_t> m_Memory;

    void RemoveAll() { m_Size = 0; }
    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }
    ~EconStyleVec() {
        Purge();
    }
};
static_assert(sizeof(EconStyleVec) == 0x18, "EconStyleVec size");

class CEconStyleInfo {
public:
    virtual ~CEconStyleInfo();
    uint8_t m_OpaqueFields[0x68]; // +0x08..+0x70 // RULE-EXCEPTION: filler-member, opaque CEconStyleInfo metadata before m_pVec70 (+0x70)
    EconStyleVec* m_pVec70;       // +0x70
    EconStyleSubObj* m_pSub78;    // +0x78
};
static_assert(offsetof(CEconStyleInfo, m_pVec70) == 0x70, "CEconStyleInfo::m_pVec70");
static_assert(offsetof(CEconStyleInfo, m_pSub78) == 0x78, "CEconStyleInfo::m_pSub78");
static_assert(sizeof(CEconStyleInfo) == 0x80, "CEconStyleInfo size");

// ---- TSocketIterator<CItemSocket_AssetModifier> (164 B x2, exact-refs) ----
class IItemSocketView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual bool IsEmpty(); // slot 10 (+0x50)
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual int GetSocketType(); // slot 19 (+0x98)
};

struct SocketAttrDefView {
    uint8_t m_OpaquePrefix[0x24]; // +0x00..+0x24 // RULE-EXCEPTION: filler-member, opaque attribute definition fields before m_nFlags (+0x24)
    uint32_t m_nFlags;            // +0x24
};
static_assert(offsetof(SocketAttrDefView, m_nFlags) == 0x24, "SocketAttrDefView::m_nFlags");

struct SocketIterEntry {
    IItemSocketView** m_ppSocket;
    const SocketAttrDefView* m_pDef;
};
static_assert(sizeof(SocketIterEntry) == 0x10, "SocketIterEntry size");

class CItemSocket_AssetModifier;

template <typename T>
class TSocketIterator {
public:
    virtual ~TSocketIterator() {}
    SocketIterEntry m_Entries[32]; // +0x08..+0x208
    int32_t m_nCount;              // +0x208
    int32_t m_nNonEmptyCount;      // +0x20c
    uint32_t m_nFilterMask;        // +0x210

    virtual bool OnIterate(const SocketAttrDefView* pDef, IItemSocketView** ppSocket) {
        IItemSocketView* pSock = *ppSocket;
        if (!pSock->IsEmpty() && pSock->GetSocketType() == 5 && (pDef->m_nFlags & m_nFilterMask)) {
            if (static_cast<uint32_t>(m_nCount) < 32u) {
                m_Entries[m_nCount].m_ppSocket = ppSocket;
                m_Entries[m_nCount].m_pDef = pDef;
                ++m_nCount;
                if (!(*ppSocket)->IsEmpty()) {
                    ++m_nNonEmptyCount;
                }
            }
        }
        return true;
    }
};
static_assert(offsetof(TSocketIterator<CItemSocket_AssetModifier>, m_nCount) == 0x208, "TSocketIterator::m_nCount");
static_assert(offsetof(TSocketIterator<CItemSocket_AssetModifier>, m_nFilterMask) == 0x210, "TSocketIterator::m_nFilterMask");

// ---- CSchemaAttributeType_Default (82 B x2, exact-refs) ----
struct SchemaAttrDefInfo {
    uint8_t m_OpaquePrefix[0x1a]; // +0x00..+0x1a // RULE-EXCEPTION: filler-member, opaque CEconItemAttributeDefinition prefix before m_bStoredAsInteger (+0x1a)
    bool m_bStoredAsInteger;      // +0x1a
};
static_assert(offsetof(SchemaAttrDefInfo, m_bStoredAsInteger) == 0x1a, "SchemaAttrDefInfo::m_bStoredAsInteger");

union SchemaAttrValue32 {
    float flVal;
    uint32_t unVal;
};

class CSchemaAttributeType_Default {
public:
    virtual ~CSchemaAttributeType_Default() {}
    virtual bool BConvertStringToEconAttributeValue(const SchemaAttrDefInfo* pDef, const char* pszStr, SchemaAttrValue32* pOut, bool bForceFloat) const;
};

// ---- CAttributeIterator_GetTypedAttributeValue<CAttribute_String, CAttribute_String> (44 B x2) ----
struct CAttribute_String {
    void CopyFrom(const CAttribute_String& src);
};

template <typename TAttr, typename TOut>
class CAttributeIterator_GetTypedAttributeValue {
public:
    virtual ~CAttributeIterator_GetTypedAttributeValue() {}
    const void* m_pTargetDef; // +0x08
    TOut* m_pOutValue;        // +0x10
    bool m_bFound;            // +0x18

    virtual bool OnIterateAttributeValue(const void* pAttrDef, const TAttr& val) {
        if (m_pTargetDef == pAttrDef) {
            m_bFound = true;
            m_pOutValue->CopyFrom(val);
        }
        return !m_bFound;
    }
};
