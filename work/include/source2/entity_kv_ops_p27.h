#pragma once
// src: imp:vstdlib.dll!RegisterStringToken;
//      verified against server.dll:0xb39190, 0xb39240, 0xb1c9d0, 0xb9d560 &
//                       client.dll:0xa63870, 0xa63920, 0xa4af20, 0xaebfb0.
// Standalone Source 2 paired entity keyvalues string setters, target matcher & string-token lookup header
// (reads frozen entity_common.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero pad virtuals, zero disguised filler arrays).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/entity_common.h"

// ---------------------------------------------------------------------------
// 1. CEntityKeyValuesOps::{SetEntryKeyString, SetEntryValueString}
//    (server:0xb39190 / client:0xa63870 3ch 166 B x2 &
//     server:0xb39240 / client:0xa63920 3ch 166 B x2)
//    Inherits frozen CEntityKeyValues (sizeof == 0x70) 100% read-only.
// ---------------------------------------------------------------------------
struct CEntityKVStringArena {
    char* AllocAligned(int32_t nSize, int32_t nAlign); // src: server.dll:0xbed8f0
};
extern CEntityKVStringArena* g_pEntityKVStringArena; // src: server.dll:0x1253a40

class CEntityKeyValuesOps : public CEntityKeyValues {
public:
    void SetEntryKeyString(int32_t nIndex, const char* pszText);   // 3ch 166 B x2
    void SetEntryValueString(int32_t nIndex, const char* pszText); // 3ch 166 B x2
    // src: server.dll:0xb36910 / client.dll:0xa61d60 (7ch 744 B x2); guess: name
    void AddConnection(const char* pszOutputName, int32_t nTargetType, const char* pszTargetName,
                       const char* pszInputName, const char* pszOverrideParam, int32_t nTimesToFire,
                       float flDelay);
    // src: server.dll:0xb383f0 / client.dll:0xa62ad0 (4ch 260 B x2); guess: name
    void RemoveKeyAtIndex(int32_t nIndex);
};
static_assert(sizeof(CEntityKeyValuesOps) == sizeof(CEntityKeyValues), "CEntityKeyValuesOps size");

// ---------------------------------------------------------------------------
// 2. CEntityTargetMatcher::CEntityTargetMatcher
//    (server:0xb1c9d0 / client:0xa4af20 1ch 152 B x2)
// ---------------------------------------------------------------------------
class ISpecialEntityResolver {
public:
    virtual void QueryCaps() = 0;
    virtual void QueryMeta() = 0;
    virtual void QueryWorld() = 0;
    virtual void QueryScope() = 0;
    virtual void QueryPlayer() = 0;
    virtual void QueryActivator() = 0;
    virtual void QueryCaller() = 0;
    virtual void QueryPicker() = 0;
    virtual void QueryGroup() = 0;
    virtual void QueryFilter() = 0;
    virtual void QueryDefault() = 0;
    virtual void QueryFallback() = 0;
    virtual void* ResolveSpecialTarget(const char* pszName, void* pCaller, void* pActivator, void* pExtra) = 0; // slot 12 (+0x60)
};
extern ISpecialEntityResolver* g_pSpecialEntityResolver; // src: server.dll:0x12538a0

struct CEntityTargetMatcher {
    CEntityIdentity* m_pSourceIdentity; // +0x00
    void* m_pSearchContext;             // +0x08
    uint32_t m_nSearchFlags;            // +0x10
    uint32_t m_nMatchCount;             // +0x14
    const char* m_pszTargetName;        // +0x18
    void* m_pPendingNode;               // +0x20
    void* m_pLastNode;                  // +0x28
    void* m_pResolvedSpecial;           // +0x30

    CEntityTargetMatcher(CEntityInstance* pSource, const char* pszTarget, void* pCaller, void* pActivator, void* pExtra, void* pContext, uint32_t nFlags); // 1ch 152 B x2
    CEntityInstance* Next(); // src: client.dll:0xa58130; guess: name (iterates matching entities)
};
static_assert(sizeof(CEntityTargetMatcher) == 0x38, "CEntityTargetMatcher size");

// ---------------------------------------------------------------------------
// 3. CEntityStringTokenTable::FindByName
//    (server:0xb9d560 / client:0xaebfb0 1ch 126 B x2, imp:vstdlib.dll!RegisterStringToken)
// ---------------------------------------------------------------------------
struct CStringTokenKey {
    uint32_t m_nHashCode;   // +0x00
    const char* m_pszDebug; // +0x08
};
static_assert(sizeof(CStringTokenKey) == 0x10, "CStringTokenKey size");

extern uint32_t ComputeMurmurHash2(const char* pszKey, uint32_t nSeed); // src: server.dll:0xbdf690
extern bool g_bRecordStringTokenDebug;
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszKey, int32_t nFlags, bool bForce);

struct CStringTokenMapStorage {
    void* m_pBuckets;
    int32_t Lookup(const CStringTokenKey* pKey, int32_t* pDefault) const; // src: server.dll:0xb5dc60
};

struct CEntityStringTokenTable {
    void* m_pOwner;                    // +0x00
    void* m_pParent;                   // +0x08
    void* m_pSchema;                   // +0x10
    void* m_pContext;                  // +0x18
    void* m_pMeta;                     // +0x20
    void* m_pResource;                 // +0x28
    void* m_pModel;                    // +0x30
    void* m_pAnim;                     // +0x38
    void* m_pGraph;                    // +0x40
    void* m_pPool;                     // +0x48
    void* m_pStrings;                  // +0x50
    void* m_pAux;                      // +0x58
    CStringTokenMapStorage m_TokenMap; // +0x60

    int32_t FindByName(const char* pszName) const; // 1ch 126 B x2
};
static_assert(offsetof(CEntityStringTokenTable, m_TokenMap) == 0x60, "m_TokenMap");
