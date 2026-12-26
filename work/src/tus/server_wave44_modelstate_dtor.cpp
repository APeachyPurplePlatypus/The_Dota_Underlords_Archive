// src: RTTI (.?AVCModelState@@ vtable server.dll:0xefa230)
// Target:
//   server.dll:0x785de0 (732 B, 162/162 insns) — CModelState::~CModelState()
// Recipe: game area, MSVC 14.29.30148 /GL (work/toolchain/link_ltcg.py) /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"

struct CModelStateSubStr {
    uint64_t m_aWords[6];
    void Reset();         // src: server.dll:0xba4340
    ~CModelStateSubStr(); // src: server.dll:0xba3a00
};
static_assert(sizeof(CModelStateSubStr) == 0x30, "CModelStateSubStr size");

struct CModelStateAnimCache {
    uint64_t m_aWords[0x90 / 8];
    ~CModelStateAnimCache(); // src: server.dll:0x785cc0
};
static_assert(sizeof(CModelStateAnimCache) == 0x90, "CModelStateAnimCache size");

struct CModelStateMeshGroup {
    uint64_t m_aWords[0x48 / 8];
    ~CModelStateMeshGroup(); // src: server.dll:0x7ac8e0
};
static_assert(sizeof(CModelStateMeshGroup) == 0x48, "CModelStateMeshGroup size");

struct CModelStateBase {
    uint64_t m_ullHeader08;
    CModelStateSubStr m_Sub10;
    CModelStateSubStr m_Sub40;
    uint64_t m_ullMeta70;
    uint64_t m_ullMeta78;
    void* m_pBuf80;
    void* m_pBuf88;
    uint32_t m_nCount90;
    uint32_t m_nVal94;
    uint32_t m_nVal98;
    uint32_t m_nVal9c;

    void ClearBuffers() {
        if (m_pBuf80) {
            g_pMemAlloc->Free(m_pBuf80);
            m_pBuf80 = nullptr;
        }
        if (m_pBuf88) {
            g_pMemAlloc->Free(m_pBuf88);
            m_pBuf88 = nullptr;
        }
        *reinterpret_cast<uint64_t*>(&m_nVal94) = 0;
        m_nCount90 = 0;
    }

    ~CModelStateBase() {
        ClearBuffers();
    }
};
static_assert(offsetof(CModelStateBase, m_pBuf80) == 0x78, "CModelStateBase::m_pBuf80");

struct CModelStateNetMem {
    void* m_pMemory;

    ~CModelStateNetMem() {
        g_pMemAlloc->Free(m_pMemory);
        m_pMemory = nullptr;
    }
};

struct CModelStateNetVec {
    int32_t m_Size;
    int32_t m_nCap;
    CModelStateNetMem m_Memory;

    ~CModelStateNetVec() {
        m_Size = 0;
    }
};
static_assert(sizeof(CModelStateNetVec) == 0x10, "CModelStateNetVec size");

class CModelState {
public:
    virtual void ModelSlot0() {}
    virtual ~CModelState();

    CModelStateBase m_Base;                                // +0x08..+0x9f
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hModel; // +0xa0
    uint64_t m_ullMetaA8;                                  // +0xa8
    uint64_t m_ullMetaB0;                                  // +0xb0
    uint64_t m_ullMetaB8;                                  // +0xb8
    void* m_pAnimGraph;                                    // +0xc0
    uint64_t m_ullAnimGraphParamC8;                        // +0xc8
    uint64_t m_ullAnimGraphParamD0;                        // +0xd0
    uint64_t m_ullAnimGraphParamD8;                        // +0xd8
    uint64_t m_ullAnimGraphParamE0;                        // +0xe0
    uint64_t m_ullAnimGraphParamE8;                        // +0xe8
    uint64_t m_ullAnimGraphParamF0;                        // +0xf0
    uint64_t m_ullAnimGraphParamF8;                        // +0xf8
    CModelStateAnimCache m_AnimCache;                      // +0x100..+0x18f
    CModelStateMeshGroup m_MeshGroup;                      // +0x190..+0x1d7
    CUtlVector<int32_t> m_vecBodyGroups;                   // +0x1d8..+0x1ef
    CUtlVector<int32_t> m_vecMaterialGroups;               // +0x1f0..+0x207
    CModelStateNetVec m_vecNetStateA;                      // +0x208..+0x217
    CModelStateNetVec m_vecNetStateB;                      // +0x218..+0x227
};
static_assert(offsetof(CModelState, m_hModel) == 0xa0, "m_hModel");
static_assert(offsetof(CModelState, m_pAnimGraph) == 0xc0, "m_pAnimGraph");
static_assert(offsetof(CModelState, m_AnimCache) == 0x100, "m_AnimCache");
static_assert(offsetof(CModelState, m_MeshGroup) == 0x190, "m_MeshGroup");
static_assert(offsetof(CModelState, m_vecBodyGroups) == 0x1d8, "m_vecBodyGroups");
static_assert(offsetof(CModelState, m_vecMaterialGroups) == 0x1f0, "m_vecMaterialGroups");
static_assert(offsetof(CModelState, m_vecNetStateA) == 0x208, "m_vecNetStateA");
static_assert(offsetof(CModelState, m_vecNetStateB) == 0x218, "m_vecNetStateB");

CModelState::~CModelState()
{
    m_Base.ClearBuffers();
    m_Base.m_Sub40.Reset();
    m_Base.m_Sub10.Reset();
    if (m_pAnimGraph) {
        g_pMemAlloc->Free(m_pAnimGraph);
        m_pAnimGraph = nullptr;
    }
}
