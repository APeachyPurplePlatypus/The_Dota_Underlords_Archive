// src: atexit destructors for global CUtlVector / IGameSystem / IRecordingList / CUtlSymbolTable / CUtlHashMapSave /
//      CUtlOrderedSet instances in client.dll (15 RVAs / 1,821 B, tier1 domain >= 0xa44650);
//      matched callee symbols from data/matches/client.jsonl:
//        0x296b80 CUtlVectorKV3<CUtlVectorKV3<void*>>::Purge,
//        0x2d2850 CUtlOrderedSet<UtlOrderedMapPair_t<const char*,void*>,uint16_t>::Purge,
//        0x190940 CUtlOrderedSet<UtlOrderedMapPair_t<int,int>,uint16_t>::Purge,
//        0xc09ec0 CUtlSymbolTable::~CUtlSymbolTable,
//        0xb8bc0  CUtlHashMapSave<uint32_t,uint32_t>::~CUtlHashMapSave,
//        0x1b60d0 CUtlOrderedSet<UtlOrderedMapPair_t<const char*,void*>,uint16_t>::~CUtlOrderedSet;
//      RTTI (.?AVIGameSystem@@ client.dll:0xd08e00, .?AVIRecordingList@@ client.dll:0xe62f48);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc_iface.h"

void PurgeUtlVectorKV3Nested(void* pVec);       // src: client.dll:0x296b80
void PurgeUtlOrderedSetStrPtr(void* pSet);      // src: client.dll:0x2d2850
void PurgeUtlOrderedSetIntInt(void* pSet);      // src: client.dll:0x190940
void DestroyClientSubobject_76a30(void* pObj);  // src: client.dll:0x76a30
void DestroyUtlSymbolTable(void* pTable);       // src: client.dll:0xc09ec0
void DestroyUtlHashMapSaveUInt(void* pMap);     // src: client.dll:0xb8bc0
void DestroyUtlOrderedSetStrPtr(void* pSet);    // src: client.dll:0x1b60d0

struct CClientPurgedVector {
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

struct CClientNestedKV3Vector : CClientPurgedVector {
    ~CClientNestedKV3Vector() {
        PurgeUtlVectorKV3Nested(this);
        ReleaseMemory();
    }
};

struct CClientOrderedSetStrPtr : CClientPurgedVector {
    ~CClientOrderedSetStrPtr() {
        PurgeUtlOrderedSetStrPtr(this);
        ReleaseMemory();
    }
};

struct CClientOrderedSetIntInt : CClientPurgedVector {
    ~CClientOrderedSetIntInt() {
        PurgeUtlOrderedSetIntInt(this);
        ReleaseMemory();
    }
};

struct CClientDoublePurgedVector : CClientPurgedVector {
    ~CClientDoublePurgedVector() {
        PurgeAndRelease();
    }
};

struct CClientSubobj76a30Vector : CClientPurgedVector {
    ~CClientSubobj76a30Vector() {
        DestroyClientSubobject_76a30(this);
        PurgeAndRelease();
    }
};

struct CClientSymbolTableVector : CClientPurgedVector {
    uint64_t m_SymbolTable; // +0x18

    ~CClientSymbolTableVector() {
        DestroyUtlSymbolTable(&m_SymbolTable);
        PurgeAndRelease();
    }
};

struct CClientOrderedSetTailVector : CClientPurgedVector {
    uint64_t m_nBucketCountOrTail; // +0x18 (mirrors server.dll:0x8c9fcb)
    uint64_t m_OrderedSet;         // +0x20

    ~CClientOrderedSetTailVector() {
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

class CAutoGameSystemWithFields10_18 : public CAutoGameSystem {
public:
    uint64_t m_pField10; // +0x10 (subclass members before CUtlVector at +0x20)
    uint64_t m_pField18; // +0x18
};

class IRecordingList {
public:
    virtual ~IRecordingList() {}
};

template <class IBase>
class CClientAppSystemVectorGlobal : public IBase {
public:
    CClientDoublePurgedVector m_vecEntries;
};

// src: str (dynamic init strings for CAutoGameSystem instances) and matched callee/RTTI types
extern CClientNestedKV3Vector g_NestedKV3Vec_114bbc8;
extern CClientNestedKV3Vector g_NestedKV3Vec_114bc68;
extern CClientOrderedSetStrPtr g_OrderedSetStrPtr_10c7fc8;
extern CClientOrderedSetIntInt g_OrderedSetIntInt_104e520;

extern CClientAppSystemVectorGlobal<CAutoGameSystemWithField10> g_C_DACWorldParticleManager; // client.dll:0x10ae898
extern CClientAppSystemVectorGlobal<CAutoGameSystemWithField10> g_UtilRemoveDefferalSystem;  // client.dll:0x10b2f38
extern CClientAppSystemVectorGlobal<IRecordingList> g_RecordingList_10b52e8;
extern CClientAppSystemVectorGlobal<CAutoGameSystemWithFields10_18> g_ColorCorrectionMgr;    // client.dll:0x10bda90

extern CClientSubobj76a30Vector g_Subobj76a30Vec_10a8238;
extern CClientSymbolTableVector g_SymbolTableVec_10aaaf0;
extern CClientSymbolTableVector g_SymbolTableVec_10b2d30;
extern uint64_t g_HashMapSave_10b9a58;
extern CClientDoublePurgedVector g_HashMapSaveVec_10b9a18;
extern CClientOrderedSetTailVector g_OrderedSetVec_10beec8;
extern CClientSymbolTableVector g_SymbolTableVec_119f0d0;
extern CClientSymbolTableVector g_SymbolTableVec_10c96e0;

// ---- Group A: 82 B ----
// client.dll:0xc72ee0 (82 B)
void __cdecl AtexitDestroyNestedKV3Vec_114bbc8() { g_NestedKV3Vec_114bbc8.~CClientNestedKV3Vector(); }
// client.dll:0xc72f40 (82 B)
void __cdecl AtexitDestroyNestedKV3Vec_114bc68() { g_NestedKV3Vec_114bc68.~CClientNestedKV3Vector(); }
// client.dll:0xc82e90 (82 B)
void __cdecl AtexitDestroyOrderedSetStrPtr_10c7fc8() { g_OrderedSetStrPtr_10c7fc8.~CClientOrderedSetStrPtr(); }
// client.dll:0xc87520 (82 B)
void __cdecl AtexitDestroyOrderedSetIntInt_104e520() { g_OrderedSetIntInt_104e520.~CClientOrderedSetIntInt(); }

// ---- Group B: 137 B ----
// client.dll:0xc75c90 (137 B) // src: str "C_DACWorldParticleManager"
void __cdecl AtexitDestroyC_DACWorldParticleManager() { g_C_DACWorldParticleManager.~CClientAppSystemVectorGlobal(); }
// client.dll:0xc78b40 (137 B) // src: str "UtilRemoveDefferalSystem"
void __cdecl AtexitDestroyUtilRemoveDefferalSystem() { g_UtilRemoveDefferalSystem.~CClientAppSystemVectorGlobal(); }
// client.dll:0xc7ca40 (137 B)
void __cdecl AtexitDestroyRecordingList_10b52e8() { g_RecordingList_10b52e8.~CClientAppSystemVectorGlobal(); }
// client.dll:0xc7f350 (137 B) // src: str "Color Correction Mgr"
void __cdecl AtexitDestroyColorCorrectionMgr() { g_ColorCorrectionMgr.~CClientAppSystemVectorGlobal(); }

// ---- Group C: 135 B ----
// client.dll:0xc703b0 (135 B)
void __cdecl AtexitDestroySubobj76a30Vec_10a8238() { g_Subobj76a30Vec_10a8238.~CClientSubobj76a30Vector(); }
// client.dll:0xc73020 (135 B)
void __cdecl AtexitDestroySymbolTableVec_10aaaf0() { g_SymbolTableVec_10aaaf0.~CClientSymbolTableVector(); }
// client.dll:0xc78760 (135 B)
void __cdecl AtexitDestroySymbolTableVec_10b2d30() { g_SymbolTableVec_10b2d30.~CClientSymbolTableVector(); }
// client.dll:0xc7d650 (135 B)
void __cdecl AtexitDestroyHashMapSaveVec_10b9a18() {
    DestroyUtlHashMapSaveUInt(&g_HashMapSave_10b9a58);
    g_HashMapSaveVec_10b9a18.~CClientDoublePurgedVector();
}
// client.dll:0xc80be0 (135 B)
void __cdecl AtexitDestroyOrderedSetVec_10beec8() { g_OrderedSetVec_10beec8.~CClientOrderedSetTailVector(); }
// client.dll:0xc83160 (135 B)
void __cdecl AtexitDestroySymbolTableVec_119f0d0() { g_SymbolTableVec_119f0d0.~CClientSymbolTableVector(); }
// client.dll:0xc853c0 (135 B)
void __cdecl AtexitDestroySymbolTableVec_10c96e0() { g_SymbolTableVec_10c96e0.~CClientSymbolTableVector(); }
