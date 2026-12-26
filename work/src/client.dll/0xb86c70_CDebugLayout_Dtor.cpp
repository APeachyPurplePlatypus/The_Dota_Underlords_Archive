// src: RTTI (.?AVCDebugLayout@panorama@@, vtable client.dll:0xcd5658, dtor client.dll:0xb86c70, 247 B);
//      uses canonical source2/panorama/panel2d.h and source2/tier1/utlvector.h.
// guess: member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlvector.h"

namespace panorama {

extern void FreeUtlStringBuffer(void** ppData); // src: client.dll:0xaf4d00

struct CPanelUtlString {
    ~CPanelUtlString() {
        if (m_pData) {
            FreeUtlStringBuffer(&m_pData);
        }
    }
    void* m_pData;
};

struct CDebugLayoutNodeA {
    ~CDebugLayoutNodeA(); // src: client.dll:0x0b8bc0
    uint64_t m_aWords[12]; // 0x60 bytes (+0x38..+0x97)
};
static_assert(sizeof(CDebugLayoutNodeA) == 0x60, "CDebugLayoutNodeA size");

struct CDebugLayoutNodeB {
    ~CDebugLayoutNodeB(); // src: client.dll:0x087910
    uint64_t m_aWords[7]; // 0x38 bytes (+0x98..+0xcf)
};
static_assert(sizeof(CDebugLayoutNodeB) == 0x38, "CDebugLayoutNodeB size");

class CDebugLayoutBase : public CPanel2D {
public:
    CDebugLayoutBase(CPanel2D* pParent, const char* pchID);
    virtual ~CDebugLayoutBase(); // src: client.dll:0xaf5df0
};

class CDebugLayout : public CDebugLayoutBase {
public:
    CDebugLayout(CPanel2D* pParent, const char* pchID) : CDebugLayoutBase(pParent, pchID) {}
    ~CDebugLayout() override {}
    static void* operator new(size_t nSize);

    uint64_t m_nUnk20;              // +0x20
    uint64_t m_nUnk28;              // +0x28
    uint64_t m_nUnk30;              // +0x30
    CDebugLayoutNodeA m_nodeA;      // +0x38
    CDebugLayoutNodeB m_nodeB;      // +0x98
    CPanelUtlString m_strA;         // +0xd0
    CPanelUtlString m_strB;         // +0xd8
    CUtlVector<void*> m_vecEntries; // +0xe0
};
static_assert(offsetof(CDebugLayout, m_nodeA) == 0x38, "CDebugLayout::m_nodeA");
static_assert(offsetof(CDebugLayout, m_nodeB) == 0x98, "CDebugLayout::m_nodeB");
static_assert(offsetof(CDebugLayout, m_strA) == 0xd0, "CDebugLayout::m_strA");
static_assert(offsetof(CDebugLayout, m_strB) == 0xd8, "CDebugLayout::m_strB");
static_assert(offsetof(CDebugLayout, m_vecEntries) == 0xe0, "CDebugLayout::m_vecEntries");
static_assert(sizeof(CDebugLayout) == 0xf8, "CDebugLayout size");

CDebugLayout* CreateDebugLayout(CPanel2D* pParent, const char* pchID) {
    return new CDebugLayout(pParent, pchID);
}

} // namespace panorama
