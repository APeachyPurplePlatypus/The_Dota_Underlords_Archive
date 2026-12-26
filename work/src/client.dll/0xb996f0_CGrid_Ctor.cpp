// src: str "CGrid::CGrid" (client.dll:0xcd8a18), "PanoramaUI" (0xd00b10),
//      "LeftMouseScrollRegion" (0xcc1098), "RightMouseScrollRegion" (0xcc10b0),
//      vtable client.dll:0xcd87a0 (CGrid::CGrid, 1430 B),
//      imp:tier0.dll!g_VProfCurrentProfile / EnterScope / ExitScope.
// guess: member field names and exact event handler names.
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pszName, int detailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_Opaque[0x1020]; // RULE-EXCEPTION: filler-member, opaque CVProfile state before m_enabled (+0x1020)
    int32_t m_enabled;        // +0x1020
};

extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile; // src: imp:tier0.dll!g_VProfCurrentProfile

namespace panorama {

extern CPanoramaSymbol g_symGrid;      // src: client.dll:0x104d228
extern CPanoramaSymbol g_symGridEvt01; // src: client.dll:0x104c130
extern CPanoramaSymbol g_symGridEvt02; // src: client.dll:0x104c134
extern CPanoramaSymbol g_symGridEvt03; // src: client.dll:0x104d208
extern CPanoramaSymbol g_symGridEvt04; // src: client.dll:0x104dc68
extern CPanoramaSymbol g_symGridEvt05; // src: client.dll:0x104c278
extern CPanoramaSymbol g_symGridEvt06; // src: client.dll:0x104c27c
extern CPanoramaSymbol g_symGridEvt07; // src: client.dll:0x104c194
extern CPanoramaSymbol g_symGridEvt08; // src: client.dll:0x104c198
extern CPanoramaSymbol g_symGridEvt09; // src: client.dll:0x104c398
extern CPanoramaSymbol g_symGridEvt10; // src: client.dll:0x104c39c
extern CPanoramaSymbol g_symGridEvt11; // src: client.dll:0x104c3a0
extern CPanoramaSymbol g_symGridEvt12; // src: client.dll:0x104d224

class CGridScrollRegion : public CPanel2D {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0
    CGridScrollRegion(CPanel2D* pParent, const char* pchID); // src: client.dll:0xbacac0

    uint8_t m_Opaque[0x50]; // RULE-EXCEPTION: filler-member, opaque scroll region state (sizeof 0x70)
};
static_assert(sizeof(CGridScrollRegion) == 0x70, "CGridScrollRegion size");

struct GridVec24 {
    int32_t m_nSize;
    int32_t m_nPad;
    void* m_pMemory;
    int32_t m_nAlloc;
    int32_t m_nGrow;

    GridVec24() : m_nSize(0), m_pMemory(nullptr), m_nAlloc(0), m_nGrow(0) {}
};
static_assert(sizeof(GridVec24) == 0x18, "GridVec24 size");

class CGrid : public CPanel2D {
public:
    CGrid(CPanel2D* pParent, const char* pchID); // client.dll:0xb996f0 (1430 B)
    ~CGrid() override;

    void InitLayout(bool bForce); // src: client.dll:0xba0110

    static bool OnEvt01(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9b990
    static bool OnEvt02(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9b930
    static bool OnEvt03(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9d300
    static bool OnEvt04(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9e5c0
    static bool OnEvt05(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9f4d0
    static bool OnEvt06(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9f2e0
    static bool OnEvt07(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9f840
    static bool OnEvt08(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9f6a0
    static bool OnEvt09(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9b850
    static bool OnEvt10(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9b750
    static bool OnEvt11(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9b430
    static bool OnEvt12(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb9b880

    bool m_bField20;                          // +0x20
    int32_t m_nField24;                       // +0x24
    int32_t m_nField28;                       // +0x28
    int32_t m_nField2C;                       // +0x2c
    CPanelPtr<IUIPanel> m_hPanel30;           // +0x30
    GridVec24 m_vec38;                        // +0x38
    void* m_pField50;                         // +0x50
    int32_t m_nField58;                       // +0x58
    float m_flField5C;                        // +0x5c
    int32_t m_nField60;                       // +0x60
    int32_t m_nField64;                       // +0x64
    int32_t m_nField68;                       // +0x68
    int32_t m_nField6C;                       // +0x6c
    bool m_bField70;                          // +0x70
    bool m_bField71;                          // +0x71
    void* m_pField78;                         // +0x78
    void* m_pField80;                         // +0x80
    void* m_pField88;                         // +0x88
    bool m_bField90;                          // +0x90
    bool m_bField91;                          // +0x91
    bool m_bField92;                          // +0x92
    bool m_bField93;                          // +0x93
    void* m_pField98;                         // +0x98
    int32_t m_nFieldA0;                       // +0xa0
    bool m_bFieldA4;                          // +0xa4
    bool m_bFieldA5;                          // +0xa5
    int32_t m_nFieldA8;                       // +0xa8
    bool m_bFieldAC;                          // +0xac
    bool m_bFieldAD;                          // +0xad
    int32_t m_nFieldB0;                       // +0xb0
    GridVec24 m_vecB8;                        // +0xb8
    CGridScrollRegion* m_pLeftScrollRegion;   // +0xd0
    CGridScrollRegion* m_pRightScrollRegion;  // +0xd8
};
static_assert(offsetof(CGrid, m_hPanel30) == 0x30, "m_hPanel30");
static_assert(offsetof(CGrid, m_vec38) == 0x38, "m_vec38");
static_assert(offsetof(CGrid, m_vecB8) == 0xb8, "m_vecB8");
static_assert(offsetof(CGrid, m_pLeftScrollRegion) == 0xd0, "m_pLeftScrollRegion");
static_assert(offsetof(CGrid, m_pRightScrollRegion) == 0xd8, "m_pRightScrollRegion");
static_assert(sizeof(CGrid) == 0xe0, "CGrid size");

// client.dll:0xb996f0 (1430 B)
CGrid::CGrid(CPanel2D* pParent, const char* pchID)
    : CPanel2D(pParent, pchID),
      m_hPanel30(),
      m_vec38(),
      m_vecB8() {
    int32_t nVProf = g_VProfCurrentProfile.m_enabled;
    if (nVProf) {
        g_VProfCurrentProfile.EnterScope("CGrid::CGrid", 0, "PanoramaUI", false, 4);
    }

    m_pPanel->SetAcceptsInput(true);
    m_pPanel->SetTabIndex(FLT_MAX);
    m_pPanel->SetSelectionPosition(FLT_MAX, FLT_MAX);

    m_nField64 = 5;
    m_nField68 = 5;
    m_nField6C = 0;
    m_nFieldA0 = 0;
    m_bField20 = false;
    m_pField50 = nullptr;
    m_flField5C = 1.0f;
    m_nField58 = 0;
    m_pField78 = nullptr;
    m_pField80 = nullptr;
    m_pField88 = nullptr;
    m_bField90 = false;
    m_bField91 = false;
    m_bField92 = true;
    m_bField93 = false;
    m_bField70 = false;
    m_bField71 = false;
    m_nField60 = 0;
    m_nField24 = 0;
    m_nField28 = 4;
    m_pField98 = nullptr;
    m_nField2C = 4;
    m_bFieldA4 = false;
    m_bFieldA5 = false;
    m_nFieldA8 = 0;
    m_bFieldAC = false;
    m_bFieldAD = false;
    m_nFieldB0 = 0;

    m_pLeftScrollRegion = new CGridScrollRegion(this, "LeftMouseScrollRegion");
    m_pRightScrollRegion = new CGridScrollRegion(this, "RightMouseScrollRegion");
    InitLayout(false);

    if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symGrid)) {
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt01, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt01), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt02, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt02), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt03, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt03), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt04, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt04), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt05, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt05), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt06, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt06), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt07, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt07), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt08, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt08), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt09, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt09), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt10, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt10), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt11, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt11), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(g_symGridEvt12, g_symGrid, UtlMakeDelegate(&CGrid::OnEvt12), false);
        }
    }

    if (nVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}

} // namespace panorama
