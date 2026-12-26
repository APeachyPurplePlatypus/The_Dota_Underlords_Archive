// src: atexit destructors for global CUtlVector / IGameSystem / ISource2GameEntities / CUtlSymbolTable / CUtlOrderedSet
//      instances in server.dll (16 RVAs / 1,852 B, tier1 domain >= 0xb0fe80);
//      matched callee symbols from data/matches/server.jsonl:
//        0x3da5b0 CUtlVectorKV3<CUtlVectorKV3<void*>>::Purge,
//        0x71cc60 CUtlOrderedSet<UtlOrderedMapPair_t<int,int>,uint16_t>::Purge,
//        0x9a860  CUtlOrderedSet<UtlOrderedMapPair_t<const char*,void*>,uint16_t>::Purge,
//        0xbe8da0 CUtlSymbolTable::~CUtlSymbolTable,
//        0x9a1e0  CUtlOrderedSet<UtlOrderedMapPair_t<const char*,void*>,uint16_t>::~CUtlOrderedSet;
//      RTTI (.?AVIGameSystem@@ server.dll:0xc8c950, .?AVISource2GameEntities@@ server.dll:0xf2bb68);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc_iface.h"

void PurgeUtlVectorKV3Nested(void* pVec);      // src: server.dll:0x3da5b0
void PurgeUtlOrderedSetIntInt(void* pSet);     // src: server.dll:0x71cc60
void PurgeUtlOrderedSetStrPtr(void* pSet);     // src: server.dll:0x9a860
void DestroyUtlSymbolTable(void* pTable);      // src: server.dll:0xbe8da0
void DestroyUtlOrderedSetStrPtr(void* pSet);   // src: server.dll:0x9a1e0

struct CServerPurgedVector {
    int32_t m_Size;             // +0x00
    int32_t m_Align04;          // +0x04
    void* m_pMemory;            // +0x08
    int32_t m_nAllocationCount; // +0x10
    int32_t m_nGrowSize;        // +0x14

    void ReleaseMemory() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    void PurgeAndRelease() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};

struct CServerNestedKV3Vector : CServerPurgedVector {
    ~CServerNestedKV3Vector() {
        PurgeUtlVectorKV3Nested(this);
        ReleaseMemory();
    }
};

struct CServerOrderedSetIntInt : CServerPurgedVector {
    ~CServerOrderedSetIntInt() {
        PurgeUtlOrderedSetIntInt(this);
        ReleaseMemory();
    }
};

struct CServerOrderedSetStrPtr : CServerPurgedVector {
    ~CServerOrderedSetStrPtr() {
        PurgeUtlOrderedSetStrPtr(this);
        ReleaseMemory();
    }
};

struct CServerDoublePurgedVector : CServerPurgedVector {
    ~CServerDoublePurgedVector() {
        PurgeAndRelease();
    }
};

struct CServerSymbolTableVector : CServerPurgedVector {
    uint64_t m_SymbolTable; // +0x18

    ~CServerSymbolTableVector() {
        DestroyUtlSymbolTable(&m_SymbolTable);
        PurgeAndRelease();
    }
};

struct CServerOrderedSetTailVector : CServerPurgedVector {
    uint64_t m_nBucketCountOrTail; // +0x18 (read at server.dll:0x8c9fcb)
    uint64_t m_OrderedSet;         // +0x20

    ~CServerOrderedSetTailVector() {
        DestroyUtlOrderedSetStrPtr(&m_OrderedSet);
        PurgeAndRelease();
    }
};

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CAutoGameSystem : public IGameSystem {
public:
    const char* m_pszName; // +0x08
};

class CAutoGameSystemWithField10 : public CAutoGameSystem {
public:
    uint64_t m_pField10; // +0x10 (first subclass member before CUtlVector at +0x18)
};

class ISource2GameEntities {
public:
    virtual ~ISource2GameEntities() {}
};

template <class IBase>
class CServerAppSystemVectorGlobal : public IBase {
public:
    CServerDoublePurgedVector m_vecEntries;
};

// src: str (dynamic init strings for CAutoGameSystem instances) and matched callee/RTTI types
extern CServerNestedKV3Vector g_NestedKV3Vec_1277c40;
extern CServerNestedKV3Vector g_NestedKV3Vec_1277c58;
extern CServerNestedKV3Vector g_NestedKV3Vec_127bef8;
extern CServerOrderedSetIntInt g_OrderedSetIntInt_11fa590;
extern CServerOrderedSetStrPtr g_OrderedSetStrPtr_11fa920;
extern CServerOrderedSetIntInt g_OrderedSetIntInt_1136478;

extern CServerAppSystemVectorGlobal<CAutoGameSystemWithField10> g_CDAC_AttackRecordManager; // server.dll:0x11ef1c0
extern CServerAppSystemVectorGlobal<CAutoGameSystemWithField10> g_VisibilityMonitor;        // server.dll:0x11f85a0
extern CServerAppSystemVectorGlobal<ISource2GameEntities> g_Source2GameEntities_11f89f0;
extern CServerAppSystemVectorGlobal<CAutoGameSystemWithField10> g_AnchorList;               // server.dll:0x11f9668
extern CServerAppSystemVectorGlobal<CAutoGameSystem> g_PVSModifier;                         // server.dll:0x11f9998

extern CServerSymbolTableVector g_SymbolTableVec_12d2308;
extern CServerSymbolTableVector g_SymbolTableVec_12d4c68;
extern CServerSymbolTableVector g_SymbolTableVec_11f2fa0;
extern CServerOrderedSetTailVector g_OrderedSetVec_11f98c0;
extern CServerSymbolTableVector g_SymbolTableVec_11faa70;

// ---- Group A: 82 B ----
// server.dll:0xc3d2b0 (82 B)
void __cdecl AtexitDestroyNestedKV3Vec_1277c40() { g_NestedKV3Vec_1277c40.~CServerNestedKV3Vector(); }
// server.dll:0xc3d310 (82 B)
void __cdecl AtexitDestroyNestedKV3Vec_1277c58() { g_NestedKV3Vec_1277c58.~CServerNestedKV3Vector(); }
// server.dll:0xc419d0 (82 B)
void __cdecl AtexitDestroyNestedKV3Vec_127bef8() { g_NestedKV3Vec_127bef8.~CServerNestedKV3Vector(); }
// server.dll:0xc45490 (82 B)
void __cdecl AtexitDestroyOrderedSetIntInt_11fa590() { g_OrderedSetIntInt_11fa590.~CServerOrderedSetIntInt(); }
// server.dll:0xc45d30 (82 B)
void __cdecl AtexitDestroyOrderedSetStrPtr_11fa920() { g_OrderedSetStrPtr_11fa920.~CServerOrderedSetStrPtr(); }
// server.dll:0xc4a450 (82 B)
void __cdecl AtexitDestroyOrderedSetIntInt_1136478() { g_OrderedSetIntInt_1136478.~CServerOrderedSetIntInt(); }

// ---- Group B: 137 B ----
// server.dll:0xc39ec0 (137 B) // src: str "CDAC_AttackRecordManager"
void __cdecl AtexitDestroyCDAC_AttackRecordManager() { g_CDAC_AttackRecordManager.~CServerAppSystemVectorGlobal(); }
// server.dll:0xc42750 (137 B) // src: str "VisibilityMonitor"
void __cdecl AtexitDestroyVisibilityMonitor() { g_VisibilityMonitor.~CServerAppSystemVectorGlobal(); }
// server.dll:0xc431c0 (137 B)
void __cdecl AtexitDestroySource2GameEntities_11f89f0() { g_Source2GameEntities_11f89f0.~CServerAppSystemVectorGlobal(); }
// server.dll:0xc44260 (137 B) // src: str "AnchorList"
void __cdecl AtexitDestroyAnchorList() { g_AnchorList.~CServerAppSystemVectorGlobal(); }
// server.dll:0xc44900 (137 B) // src: str "PVSModifier"
void __cdecl AtexitDestroyPVSModifier() { g_PVSModifier.~CServerAppSystemVectorGlobal(); }

// ---- Group C: 135 B ----
// server.dll:0xc3b9a0 (135 B)
void __cdecl AtexitDestroySymbolTableVec_12d2308() { g_SymbolTableVec_12d2308.~CServerSymbolTableVector(); }
// server.dll:0xc3c650 (135 B)
void __cdecl AtexitDestroySymbolTableVec_12d4c68() { g_SymbolTableVec_12d4c68.~CServerSymbolTableVector(); }
// server.dll:0xc3d3f0 (135 B)
void __cdecl AtexitDestroySymbolTableVec_11f2fa0() { g_SymbolTableVec_11f2fa0.~CServerSymbolTableVector(); }
// server.dll:0xc446a0 (135 B)
void __cdecl AtexitDestroyOrderedSetVec_11f98c0() { g_OrderedSetVec_11f98c0.~CServerOrderedSetTailVector(); }
// server.dll:0xc45ec0 (135 B)
void __cdecl AtexitDestroySymbolTableVec_11faa70() { g_SymbolTableVec_11faa70.~CServerSymbolTableVector(); }
