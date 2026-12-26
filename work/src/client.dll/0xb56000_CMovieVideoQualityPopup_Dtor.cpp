// src: RTTI (.?AVCMovieVideoQualityPopup@panorama@@, vtable client.dll:0xccf160, dtor client.dll:0xb56000, 175 B);
//      uses canonical source2/panorama/panel2d.h and source2/tier1/utlvector.h.
// guess: intermediate base class name (CMovieVideoQualityPopupBase) and member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlvector.h"

namespace panorama {

class CMoviePopupPanelBase : public CPanel2D {
public:
    CMoviePopupPanelBase(CPanel2D* pParent, const char* pchID);
    virtual ~CMoviePopupPanelBase(); // src: client.dll:0xaf5df0
};

class CMovieControlPopupBase : public CMoviePopupPanelBase {
public:
    CMovieControlPopupBase(CPanel2D* pParent, const char* pchID) : CMoviePopupPanelBase(pParent, pchID) {}
    ~CMovieControlPopupBase() override {} // src: RTTI (.?AVCMovieControlPopupBase@panorama@@, vtable client.dll:0xccec60)

    uint64_t m_nUnk20; // +0x20
    uint64_t m_nUnk28; // +0x28
    uint64_t m_nUnk30; // +0x30
};
static_assert(sizeof(CMovieControlPopupBase) == 0x38, "CMovieControlPopupBase size");

class CMovieVideoQualityPopup : public CMovieControlPopupBase {
public:
    CMovieVideoQualityPopup(CPanel2D* pParent, const char* pchID) : CMovieControlPopupBase(pParent, pchID) {}
    ~CMovieVideoQualityPopup() override {}
    static void* operator new(size_t nSize);

    CUtlVector<void*> m_vecQualities; // +0x38
};
static_assert(offsetof(CMovieVideoQualityPopup, m_vecQualities) == 0x38, "CMovieVideoQualityPopup::m_vecQualities");
static_assert(sizeof(CMovieVideoQualityPopup) == 0x50, "CMovieVideoQualityPopup size");

CMovieVideoQualityPopup* CreateMovieVideoQualityPopup(CPanel2D* pParent, const char* pchID) {
    return new CMovieVideoQualityPopup(pParent, pchID);
}

} // namespace panorama
