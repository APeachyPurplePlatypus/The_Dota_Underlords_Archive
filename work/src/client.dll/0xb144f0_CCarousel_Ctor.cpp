// src: RTTI (.?AVCCarousel@panorama@@, vtable client.dll:0xcc0dd0, ctor 0xb144f0, 1218 B),
//      str "LeftMouseScrollRegion" (0xcc1098), "RightMouseScrollRegion" (0xcc10b0).
// guess: member field names and exact event handler names.
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symCarousel;      // src: client.dll:0x104bafc
extern CPanoramaSymbol g_symCarouselEvt01; // src: client.dll:0x104c130
extern CPanoramaSymbol g_symCarouselEvt02; // src: client.dll:0x104c134
extern CPanoramaSymbol g_symCarouselEvt03; // src: client.dll:0x104baf0
extern CPanoramaSymbol g_symCarouselEvt04; // src: client.dll:0x104dc68
extern CPanoramaSymbol g_symCarouselEvt05; // src: client.dll:0x104bb08
extern CPanoramaSymbol g_symCarouselEvt06; // src: client.dll:0x104bb0c

class CMouseScrollRegion : public CPanel2D {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0
    CMouseScrollRegion(CPanel2D* pParent, const char* pchID); // src: client.dll:0xbacac0

    uint8_t m_Opaque[0x50]; // RULE-EXCEPTION: filler-member, opaque scroll region state (sizeof 0x70)
};
static_assert(sizeof(CMouseScrollRegion) == 0x70, "CMouseScrollRegion size");

struct CarouselMetric {
    CarouselMetric() : m_nValue(0x800000), m_nUnit(0) {}
    int32_t m_nValue;
    int32_t m_nUnit;
};

struct CarouselVec24 {
    int32_t m_nSize;
    int32_t m_nPad;
    void* m_pMemory;
    int32_t m_nAlloc;
    int32_t m_nGrow;

    CarouselVec24() : m_nSize(0), m_pMemory(nullptr), m_nAlloc(0), m_nGrow(0) {}
};
static_assert(sizeof(CarouselVec24) == 0x18, "CarouselVec24 size");

// src: RTTI .?AVCCarousel@panorama@@
class CCarousel : public CPanel2D {
public:
    CCarousel(CPanel2D* pParent, const char* pchID); // client.dll:0xb144f0 (1218 B)
    ~CCarousel() override;

    void InitCarousel(); // src: client.dll:0xb19db0

    static bool OnEvt01(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb177b0
    static bool OnEvt02(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb17750
    static bool OnEvt03(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb1b3f0
    static bool OnEvt04(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb173f0
    static bool OnEvt05(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb1bf70
    static bool OnEvt06(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb172d0

    void* m_pField20;                         // +0x20
    void* m_pField28;                         // +0x28
    CMouseScrollRegion* m_pLeftScrollRegion;  // +0x30
    CMouseScrollRegion* m_pRightScrollRegion; // +0x38
    CPanelPtr<IUIPanel> m_hPanel40;           // +0x40
    int32_t m_nField48;                       // +0x48
    bool m_bField4C;                          // +0x4c
    CarouselMetric m_Metric50;                // +0x50
    bool m_bField58;                          // +0x58
    bool m_bField59;                          // +0x59
    int32_t m_nField5C;                       // +0x5c
    int32_t m_nField60;                       // +0x60
    int32_t m_nPad64;                         // +0x64
    CarouselVec24 m_vec68;                    // +0x68
    CarouselVec24 m_vec80;                    // +0x80
    CarouselVec24 m_vec98;                    // +0x98
    CarouselVec24 m_vecB0;                    // +0xb0
    CarouselVec24 m_vecC8;                    // +0xc8
    CarouselVec24 m_vecE0;                    // +0xe0
    bool m_bFieldF8;                          // +0xf8
    bool m_bFieldF9;                          // +0xf9
    void* m_pField100;                        // +0x100
    void* m_pField108;                        // +0x108
    void* m_pField110;                        // +0x110
    bool m_bField118;                         // +0x118
    bool m_bField119;                         // +0x119
    bool m_bField11A;                         // +0x11a
    int32_t m_nField11C;                      // +0x11c
    CPanelPtr<IUIPanel> m_hPanel120;          // +0x120
    void* m_pField128;                        // +0x128
    bool m_bField130;                         // +0x130
    bool m_bField131;                         // +0x131
    int32_t m_nField134;                      // +0x134
};
static_assert(offsetof(CCarousel, m_pLeftScrollRegion) == 0x30, "m_pLeftScrollRegion");
static_assert(offsetof(CCarousel, m_hPanel40) == 0x40, "m_hPanel40");
static_assert(offsetof(CCarousel, m_Metric50) == 0x50, "m_Metric50");
static_assert(offsetof(CCarousel, m_vec68) == 0x68, "m_vec68");
static_assert(offsetof(CCarousel, m_vecE0) == 0xe0, "m_vecE0");
static_assert(offsetof(CCarousel, m_hPanel120) == 0x120, "m_hPanel120");
static_assert(sizeof(CCarousel) == 0x138, "CCarousel size");

// client.dll:0xb144f0 (1218 B)
CCarousel::CCarousel(CPanel2D* pParent, const char* pchID)
    : CPanel2D(pParent, pchID),
      m_hPanel40(),
      m_Metric50(),
      m_vec68(),
      m_vec80(),
      m_vec98(),
      m_vecB0(),
      m_vecC8(),
      m_vecE0(),
      m_hPanel120() {
    m_pPanel->SetAcceptsFocus(true);

    m_Metric50.m_nValue = 0;
    m_Metric50.m_nUnit = 1;
    m_pField28 = nullptr;
    m_bField4C = false;
    m_nField48 = 0;
    m_nField5C = 0;
    m_nField60 = 0;
    m_bFieldF8 = false;
    m_bFieldF9 = false;
    m_bField58 = false;
    m_bField118 = false;
    m_pField20 = nullptr;
    m_hPanel40 = CPanelPtr<IUIPanel>();
    m_pField100 = nullptr;
    m_bField119 = false;
    m_bField11A = false;
    m_pField110 = nullptr;
    m_nField11C = 0;
    m_bField59 = true;
    m_pField128 = nullptr;
    m_bField130 = false;
    m_bField131 = false;
    m_nField134 = 0;

    static CPanoramaSymbol s_symLeft("LeftMouseScrollRegion");
    static CPanoramaSymbol s_symRight("RightMouseScrollRegion");

    m_pLeftScrollRegion = new CMouseScrollRegion(this, "LeftMouseScrollRegion");
    m_pLeftScrollRegion->AddClass(s_symLeft);

    m_pRightScrollRegion = new CMouseScrollRegion(this, "RightMouseScrollRegion");
    m_pRightScrollRegion->AddClass(s_symRight);

    m_pPanel->SetTabIndex(FLT_MAX);
    m_pPanel->SetSelectionPosition(FLT_MAX, FLT_MAX);

    if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symCarousel)) {
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symCarouselEvt01, g_symCarousel, UtlMakeDelegate(&CCarousel::OnEvt01), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symCarouselEvt02, g_symCarousel, UtlMakeDelegate(&CCarousel::OnEvt02), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symCarouselEvt03, g_symCarousel, UtlMakeDelegate(&CCarousel::OnEvt03), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symCarouselEvt04, g_symCarousel, UtlMakeDelegate(&CCarousel::OnEvt04), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symCarouselEvt05, g_symCarousel, UtlMakeDelegate(&CCarousel::OnEvt05), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symCarouselEvt06, g_symCarousel, UtlMakeDelegate(&CCarousel::OnEvt06), false);
        }
    }

    InitCarousel();
}

} // namespace panorama
