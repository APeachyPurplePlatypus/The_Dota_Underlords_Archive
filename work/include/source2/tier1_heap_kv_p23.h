#pragma once
// src: public/tier1/utlsymbol.h, public/tier1/utlstring.h;
//      imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!?Purge@CBufferString@@QEAAXH@Z;
//      verified against server.dll:0xbdd3a0, 0xbd09a0, 0xbd0a40, 0xbd4600, 0xbce7e0 &
//                       client.dll:0xbf2430, 0xbf24d0, 0xbf35b0, 0xbe4a40.
// Standalone Source 2 paired Tier1 UtlString & rr2 ResponseSystem helpers header
// (reads frozen tier1_containers.h, tier1/utlsymbol.h, tier1/kv3_textparser.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1_containers.h"
#include "source2/tier1/utlsymbol.h"
#include "source2/tier1/kv3_textparser.h"
#include "source2/tier1_rr2_p19.h"

// ---------------------------------------------------------------------------
// 1. CUtlStringEnsure::GetForModify (inherits frozen CUtlString read-only;
//    server.dll:0xbdd3a0, 53 B, exact-refs)
// ---------------------------------------------------------------------------
class CUtlStringEnsure : public CUtlString {
public:
    char* GetForModify(); // 53 B, exact-refs
};
static_assert(sizeof(CUtlStringEnsure) == sizeof(CUtlString), "CUtlStringEnsure size");

// ---------------------------------------------------------------------------
// 2. rr2 response symbol table, criteria set & rule registrar
//    (server:0xbd09a0, 0xbd0a40, 0xbd4600, 0xbce7e0 &
//     client:0xbf2430, 0xbf24d0, 0xbf35b0, 0xbe4a40)
// ---------------------------------------------------------------------------
// src: server.dll:0xbcfc00 / client.dll:0xbf19b0 (tier1 resourcename.cpp; body in work/src/tus/tier1_resourcename_fixup.cpp)
bool FixupResourceName(const char* pName, CBufferString* pOut);

namespace rr2 {


class CResponseSymbolTable {
public:
    int32_t FindToken(const char* pszName) const; // 147 B x2: FixupResourceName into a stack buffer, then Find
    const char* GetString(uint16_t nSym) const;   // 28 B x2: CUtlSymbolTable::String

    CUtlVector<uint32_t> m_vecTokenMap; // +0x00..+0x18
    CUtlSymbolTable m_SymbolTable; // +0x18..+0x98
};
static_assert(offsetof(CResponseSymbolTable, m_SymbolTable) == 0x18, "CResponseSymbolTable::m_SymbolTable");


class CResponseRuleRegistrar {
public:
    explicit CResponseRuleRegistrar(const char* pszName); // 70 B x2
    virtual ~CResponseRuleRegistrar() {}

    CResponseRuleRegistrar* m_pNext; // +0x08
    CUtlString m_sName;              // +0x10
    int32_t m_nFlags;                // +0x18
};
static_assert(offsetof(CResponseRuleRegistrar, m_pNext) == 0x08, "CResponseRuleRegistrar::m_pNext");
static_assert(offsetof(CResponseRuleRegistrar, m_sName) == 0x10, "CResponseRuleRegistrar::m_sName");
static_assert(offsetof(CResponseRuleRegistrar, m_nFlags) == 0x18, "CResponseRuleRegistrar::m_nFlags");

extern CResponseRuleRegistrar* g_pResponseRuleList; // src: server:0x125a578

} // namespace rr2
