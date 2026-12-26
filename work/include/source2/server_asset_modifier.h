#pragma once
// src: RTTI (.?AVCAssetModifier@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!V_stricmp_fast).
// Standalone Source 2 server CAssetModifier header.

#include <stddef.h>
#include <stdint.h>
#include "tier1/keyvalues.h"
#include "tier1/utlleanvector.h"
#include "tier1/utlstring.h"
#include "tier1_containers.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
}

// One parsed condition: the criteria value called m_Name, shifted right by m_nShift and masked with m_nMask, lies between
// m_nMin and m_nMax. guess: type and member names. src: layout from the constructor (server.dll:0x998680) and the parser
// (0x998bb0). Not CAssetModifierCriteria::CriteriaVal_t: that stored name belongs to the 8-byte elements of 0x209de0.
struct AssetModifierCondition_t {
    AssetModifierCondition_t() {}
    AssetModifierCondition_t(CUtlStringToken name, int nMin, int nMax, int nMask = -1, int nShift = 0)
        : m_Name(name), m_nMin(nMin), m_nMax(nMax), m_nMask(nMask), m_nShift(nShift) {}
    CUtlStringToken m_Name;
    int m_nMin;
    int m_nMax;
    int m_nMask;
    int m_nShift;
};
static_assert(sizeof(AssetModifierCondition_t) == 0x14, "AssetModifierCondition_t size");

// The values that conditions are tested against.
// src: stored template name CUtlLeanVectorFixedGrowableBase<struct CAssetModifierCriteria::CriteriaVal_t,8,short> (server.dll:0xf98170)
class CAssetModifierCriteria {
public:
    struct CriteriaVal_t {
        CriteriaVal_t() {}

        CUtlStringToken m_Name; // guess: member names
        int m_nValue;
    };

    bool GetValue(CUtlStringToken name, int& nValue) const { // guess: name
        for (int i = 0; i < m_Values.Count(); ++i) {
            if (name.m_nHashCode == m_Values[i].m_Name.m_nHashCode) {
                nValue = m_Values[i].m_nValue;
                return true;
            }
        }
        return false;
    }

    CUtlLeanVectorFixedGrowable<CriteriaVal_t, 8> m_Values; // guess: name
};

struct AssetModifierConditionList_t { // guess: name; one allocation of 4 + 0x14 * m_nCount bytes
    int m_nCount;
    AssetModifierCondition_t m_Conditions[1];
};

// guess: type and member names; what one modifier reports about itself, 0x20 bytes. src: server.dll:0x9ad1f0.
struct AssetModifierInfo_t {
    const char* m_pszType;     // GetTypeName()
    const char* m_pszAsset;    // m_sAsset
    const char* m_pszModifier; // m_sModifier
    KeyValues* m_pKV;
};
static_assert(sizeof(AssetModifierInfo_t) == 0x20, "AssetModifierInfo_t size");

// ---- CAssetModifier ----
// src: constructor server.dll:0x998680 / client.dll:0x8e4b00; the vtable has 6 slots (server.dll 0xf99328).
class CAssetModifier {
public:
    // guess: parameter names; the link removed the second one, which the constructor does not read.
    CAssetModifier(KeyValues* pKV, KeyValues* pDefinition, bool bParseCriteria, int nMinPriority);
    // src: expanded in every deleting destructor, e.g. server.dll:0x9d7c50 / client.dll:0x8d93c0 (the classes of 0x30 bytes, folded)
    virtual ~CAssetModifier() {
        if (m_pKV)
            delete m_pKV;
        if (m_pConditions)
            g_pMemAlloc->Free(m_pConditions);
    }
    virtual void Parse(KeyValues* pDefinition); // slot 1 guess: name from asset_modifiers_g10.h (CActivityModifier 0x99a3e0); base 0x95180 is empty
    virtual int GetType() = 0;                  // slot 2 guess: name; per-class unique id, see econ_asset_modifier_types.h
    virtual const char* GetTypeName() = 0;      // slot 3 guess: name; returns the schema type string ("activity", "announcer", ...)
    // slot 4: base empty (0x95180), overridden by CParticleModifier / CModelModifier. guess: name; the item definition's precache
    // function passes its context (server.dll:0x9a7107 to 0x9991e0, client.dll:0x8e5660)
    virtual void Precache(struct CEntityPrecacheContext* pContext) const;
    virtual bool MatchesAssetName(const char* pszAssetName) const; // slot 5 (called at server.dll:0x2d93f4); server.dll:0x9da860 (38 B)

    // guess: name; expanded in server.dll:0x999370, 0x9999d0, client.dll:0x8e57f0. Without criteria every modifier applies.
    bool MatchesCriteria(const CAssetModifierCriteria* pCriteria) const {
        if (!m_pConditions || !pCriteria)
            return true;
        int nCount = m_pConditions->m_nCount;
        const AssetModifierCondition_t* pCondition = m_pConditions->m_Conditions;
        for (int i = 0; i < nCount; ++i, ++pCondition) {
            int nValue;
            if (!pCriteria->GetValue(pCondition->m_Name, nValue))
                return false;
            nValue = (nValue >> pCondition->m_nShift) & pCondition->m_nMask;
            if (nValue < pCondition->m_nMin || nValue > pCondition->m_nMax)
                return false;
        }
        return true;
    }

    int ParseConditions(const char* pszText, AssetModifierCondition_t* pConditions, int nMaxConditions); // guess: name; server.dll:0x998bb0, client.dll:0x8e5030

    void AppendInfo(CUtlVector<AssetModifierInfo_t>& vecInfos); // guess: name; server.dll:0x9ad1f0, client.dll:0x9058f0 (289 B)

    CUtlString m_sAsset;                 // +0x08 guess: name; key "asset"
    CUtlString m_sModifier;              // +0x10 guess: name; key "modifier"
    AssetModifierConditionList_t* m_pConditions; // +0x18 guess: name; keys "style" and "criteria"
    KeyValues* m_pKV;                    // +0x20 guess: name; copy of the item definition's entry
    int16_t m_nMinPriority;              // +0x28 guess: name; INT16_MIN with the key "minimum_priority"
};
static_assert(sizeof(CAssetModifier) == 0x30, "CAssetModifier size");
static_assert(offsetof(CAssetModifier, m_sAsset) == 0x08, "CAssetModifier::m_sAsset");
static_assert(offsetof(CAssetModifier, m_pKV) == 0x20, "CAssetModifier::m_pKV");
