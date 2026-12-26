// src: RTTI (.?AVCDelayLoadList@panorama@@, vtable client.dll:0xcd08a0, dtor client.dll:0xb615f0, 131 B);
//      uses canonical source2/panorama/panel2d.h and <functional>.
// guess: member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <functional>

#include "source2/panorama/panel2d.h"

namespace panorama {

class CDelayLoadListOwned {
public:
    virtual ~CDelayLoadListOwned() = default;
};

class CDelayLoadListBase : public CPanel2D {
public:
    CDelayLoadListBase(CPanel2D* pParent, const char* pchID);
    virtual ~CDelayLoadListBase(); // src: client.dll:0xaf5df0
};

class CDelayLoadList : public CDelayLoadListBase {
public:
    CDelayLoadList(CPanel2D* pParent, const char* pchID) : CDelayLoadListBase(pParent, pchID) {}

    ~CDelayLoadList() override {
        delete m_pOwned;
    }

    static void* operator new(size_t nSize);

    uint64_t m_nUnk20;                // +0x20
    uint64_t m_nUnk28;                // +0x28
    uint64_t m_nUnk30;                // +0x30
    uint64_t m_nUnk38;                // +0x38
    uint64_t m_nUnk40;                // +0x40
    uint64_t m_nUnk48;                // +0x48
    std::function<void()> m_fnUpdate; // +0x50..+0x90
    uint64_t m_nUnk90;                // +0x90
    CDelayLoadListOwned* m_pOwned;    // +0x98
    uint64_t m_nUnkA0;                // +0xa0
};
static_assert(offsetof(CDelayLoadList, m_fnUpdate) == 0x50, "CDelayLoadList::m_fnUpdate");
static_assert(offsetof(CDelayLoadList, m_pOwned) == 0x98, "CDelayLoadList::m_pOwned");
static_assert(sizeof(CDelayLoadList) == 0xa8, "CDelayLoadList size");

CDelayLoadList* CreateDelayLoadList(CPanel2D* pParent, const char* pchID) {
    return new CDelayLoadList(pParent, pchID);
}

} // namespace panorama
