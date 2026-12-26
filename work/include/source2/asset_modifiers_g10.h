#pragma once
// src: RTTI (.?AVCParticleCombined@@, .?AVCActivityModifier@@);
//      str `"order"`, `"ALL"`, `"gesture"`;
//      disasm server.dll:0x9d8380 (37 B) / 0x99a3e0 (145 B),
//             client.dll:0x8daca0 (37 B) / 0x8e6990 (145 B).
// Source 2 visual asset modifier parsers (reuses frozen tier1_containers.h CUtlString read-only).

#include <stddef.h>
#include <stdint.h>

#include "tier1_containers.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
}

struct AssetModifierKV {
    int GetInt(const char* pszKey, int nDef);
};

// ---- CParticleCombined (37 B x2) ----
class CParticleCombined {
public:
    virtual ~CParticleCombined();
    uint8_t m_OpaquePrefix[0x18]; // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque CParticleCombined base fields before m_pKV (+0x20)
    AssetModifierKV* m_pKV;       // +0x20
    uint8_t m_OpaqueMid[0x10];    // +0x28..+0x38 // RULE-EXCEPTION: filler-member, opaque CParticleCombined fields before m_nOrder (+0x38)
    int32_t m_nOrder;             // +0x38

    virtual void Parse();
};
static_assert(offsetof(CParticleCombined, m_pKV) == 0x20, "CParticleCombined::m_pKV");
static_assert(offsetof(CParticleCombined, m_nOrder) == 0x38, "CParticleCombined::m_nOrder");

// ---- CActivityModifier (145 B x2) ----
class IActivityLookupSys {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual int LookupActivity(const char* pszName) = 0; // slot 36 (+0x120)
};
extern IActivityLookupSys* g_pActivityLookupSys;

inline int LookupActivityIndex(const CUtlString& sName) {
    const char* psz = sName.Get();
    return g_pActivityLookupSys ? g_pActivityLookupSys->LookupActivity(psz) : -1;
}

class CActivityModifier {
public:
    virtual ~CActivityModifier() {}
    CUtlString m_sActivity;       // +0x08
    uint8_t m_OpaqueMid[0x10];    // +0x10..+0x20 // RULE-EXCEPTION: filler-member, opaque CAssetModifier base fields before m_pKV (+0x20)
    AssetModifierKV* m_pKV;       // +0x20
    uint64_t m_nReserved28;       // +0x28
    int32_t m_nActivityId;        // +0x30
    bool m_bAll;                  // +0x34
    bool m_bGesture;              // +0x35

    virtual void Parse();
};
static_assert(offsetof(CActivityModifier, m_sActivity) == 0x08, "CActivityModifier::m_sActivity");
static_assert(offsetof(CActivityModifier, m_pKV) == 0x20, "CActivityModifier::m_pKV");
static_assert(offsetof(CActivityModifier, m_nActivityId) == 0x30, "CActivityModifier::m_nActivityId");
static_assert(offsetof(CActivityModifier, m_bAll) == 0x34, "CActivityModifier::m_bAll");
static_assert(offsetof(CActivityModifier, m_bGesture) == 0x35, "CActivityModifier::m_bGesture");
