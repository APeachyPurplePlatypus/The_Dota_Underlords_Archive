#pragma once
// src: RTTI (.?AVCrr2Payload@@, .?AVCResponseCriteriaSet@@, .?AVCCoJob@@ in server.dll & client.dll);
//      imp:tier0.dll!g_pMemAlloc;
//      str "undefined", "%s: %s", "null", "WOL: 0x%p (%s)", "DelayedStart",
//          "active", "not started", "netmsg", "sleep for time", "waiting for lock",
//          "yielding", "SQL", "work item", "job", "manual".
// Standalone paired 2-DLL tier1 / rr2 / CCoJob header
// (reads frozen tier0_memalloc.h, tier1_paired_p18.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <typeinfo>

#include "source2/tier0_memalloc.h"
#include "source2/tier1_paired_p18.h"
#include "source2/tier1/utlsymbol.h"
#include "source2/tier1/cojob.h"

// ---------------------------------------------------------------------------
// 1. CConCommandPlaceholderList::Remove (server:0xbdb1b0, client:0xbf98e0; 4ch, 119 B x2)
// ---------------------------------------------------------------------------
struct CConCommandPlaceholderNode {
    char* m_pName;                              // +0x00
    uint64_t m_nFlags;                          // +0x08
    void* m_pCommand;                           // +0x10
    CConCommandPlaceholderNode* m_pNext;        // +0x18

    static void PurgeOwnedName(char** ppStr);   // src: server:0xbdd1b0, client:0xbf7080
    ~CConCommandPlaceholderNode() {
        if (m_pName) {
            PurgeOwnedName(&m_pName);
        }
    }
};
static_assert(offsetof(CConCommandPlaceholderNode, m_pCommand) == 0x10, "Node::m_pCommand");
static_assert(offsetof(CConCommandPlaceholderNode, m_pNext) == 0x18, "Node::m_pNext");
static_assert(sizeof(CConCommandPlaceholderNode) == 0x20, "Node size");

extern CConCommandPlaceholderNode* g_pConCommandPlaceholderHead; // src: server:0x125b0b8, client:0x1115ea8
void RemoveConCommandPlaceholder(void* pCmd);                    // server:0xbdb1b0, client:0xbf98e0 (4ch, 119 B x2)

// ---------------------------------------------------------------------------
// 2. CResponseCriteriaSet::Reset (server:0xbd6ae0, client:0xbf4290; 25 B x2)
// ---------------------------------------------------------------------------
extern void PurgeResponseCriteriaFields(void* pCriteriaSet); // src: server:0x095180
extern void* g_pResponseCriteriaPool;                        // src: server:0x1183620
extern void ReleaseResponseCriteriaPool(void* pPool);        // src: server:0xbd9e10

// src: RTTI .?AVCResponseCriteriaSet@@; public counterpart: Source SDK 2013 responserules CriteriaSet
// (AppendCriteria(const char*, const char*, float) -> AppendCriteria(CUtlSymbol, ...), Merge(const char*)).
namespace rr2 {
extern CUtlSymbolTable* g_pResponseCriteriaSymbols; // src: server:0x125a5a8 (SDK: CriteriaSet::sm_CriteriaSymbols)
}

class CResponseCriteriaSet {
public:
    void Reset(); // server:0xbd6ae0, client:0xbf4290 (25 B x2)
    void AppendCriteria(CUtlSymbol criterion, const char* value, float weight);     // src: server:0xbd46e0
    void AppendCriteria(const char* pCriteriaName, const char* value, float weight); // src: server:0xbd4600, client:0xbf35b0 (89 B x2)
    void Merge(const char* modifiers);                                               // src: server:0xbd58b0 (SDK 2013 CriteriaSet::Merge(const char*))
};

// ---------------------------------------------------------------------------
// 3. Crr2Payload::CalcSize (server:0xbd8da0; 256 B, exact-refs)
// ---------------------------------------------------------------------------
#pragma pack(push, 1)
struct RR2PayloadEntry_t {
    uint16_t m_nKey;      // +0x00
    int16_t m_nSubCount;  // +0x02
    uint8_t m_nType;      // +0x04
    uint64_t m_nPayloadA; // +0x05
    uint64_t m_nPayloadB; // +0x0d
};
#pragma pack(pop)
static_assert(sizeof(RR2PayloadEntry_t) == 0x15, "RR2PayloadEntry_t size");

class Crr2Payload {
public:
    uint64_t m_nHeaderA;            // +0x00
    uint64_t m_nHeaderB;            // +0x08
    int32_t m_nEntryCount;          // +0x10
    int32_t m_nReserved14;          // +0x14
    RR2PayloadEntry_t* m_pEntries;  // +0x18

    size_t CalcSize() const; // server:0xbd8da0 (256 B, exact-refs)
};
static_assert(offsetof(Crr2Payload, m_nEntryCount) == 0x10, "Crr2Payload::m_nEntryCount");
static_assert(offsetof(Crr2Payload, m_pEntries) == 0x18, "Crr2Payload::m_pEntries");

// ---------------------------------------------------------------------------
// 4. CCoJob paired 2-DLL methods (client + server)
//    - GetYieldDesc  (client:0xbfbb40, server:0xbe9f30; 3ch, 221 B x2)
//    - GetName       (client:0xbfbae0, server:0xbe9ed0; 93 B x2)
//    - StartDelayed  (client:0xbfc110, server:0xbea500; 73 B x2)
//    - Start         (client:0xbfc160, server:0xbea550; 116 B x2)
// ---------------------------------------------------------------------------
// The class itself (typed) is source2/tier1/cojob.h.
struct CCoJobDescBuffer {
    void Format(const char* pszFmt, ...); // src: client:0x224e10
    char m_szData[256];
};
extern CCoJobDescBuffer g_CoJobDescBuffer; // src: client:0x112d890
extern bool g_bCoJobDelayedStart;          // src: client:0x112d95c

