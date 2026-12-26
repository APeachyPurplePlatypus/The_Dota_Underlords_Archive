#pragma once
// CResponseCriteriaSet (response-rules criteria set of the game code).
// src: str "CUtlRBTree<struct CResponseCriteriaSet::CritEntry_t,short,bool (__cdecl*)(struct CResponseCriteriaSet::CritEntry_t const &,
//      struct CResponseCriteriaSet::CritEntry_t const &),...>::NewNode" (server.dll:0xbd5c60, client.dll:0xbf3ca0);
//      mac552 typeinfo "20CResponseCriteriaSet".
// Layout of CritEntry_t: public Source SDK 2013 game/server/AI_Criteria.h (AI_CriteriaSet::CritEntry_t: symbol, 64-character
// value, weight); the shipped tree node is 0x50 bytes with a short index (NewNode grows by 0x50: server.dll:0xbd5cfe), which is
// 8 bytes of links + this 72-byte entry.
#include <stddef.h>
#include "tier1/utlsymbol.h"
#include "tier1/utlrbtree.h"

class CResponseCriteriaSet {
public:
    struct CritEntry_t {
        CUtlSymbol criterion;
        char value[64];
        float weight;
    };

    // src: constructor client.dll:0xbf3570 (vtable client.dll:0xcef3f0 with one slot; the tree with the less function 0xb8a60;
    //      0; true); public Source SDK 2013 responserules CriteriaSet for the member names and the AppendCriteria overloads
    CResponseCriteriaSet();
    ~CResponseCriteriaSet(); // src: client.dll:0x6cbb50 (the tree is purged; no vtable store);
    //      called out of line by client.dll:0x6cc7a0, 0x6cc910, 0x22a3c0, so it is not implicit
    virtual void Reset(); // slot 0, src: client.dll:0xbf4290, server.dll:0xbd6ae0

    void AppendCriteria(CUtlSymbol criterion, const char* value, float weight = 1.0f);     // src: client.dll:0xbf3710
    void AppendCriteria(const char* pCriteriaName, const char* value, float weight = 1.0f); // src: client.dll:0xbf35b0
    void AppendCriteria(const char* pCriteriaName, int value, float weight = 1.0f);         // src: client.dll:0xbf3610 ("%i")
    void AppendCriteria(const char* pCriteriaName, unsigned int value, float weight = 1.0f); // src: client.dll:0xbf3690 ("%u")

    int FindCriterionIndex(CUtlSymbol criterion) const; // inlined into the next one
    int FindCriterionIndex(const char* name) const; // src: server.dll:0xbd4ed0, public Source SDK 2013 name

    typedef CUtlRBTree<CritEntry_t, short> Dict_t;
    Dict_t m_Lookup;             // +0x08
    int m_nNumPrefixedContexts;  // +0x30
    bool m_bOverrideOnAppend;    // +0x34
};
static_assert(sizeof(CResponseCriteriaSet::CritEntry_t) == 72, "CResponseCriteriaSet::CritEntry_t");
static_assert(sizeof(CResponseCriteriaSet) == 0x38, "CResponseCriteriaSet size");
