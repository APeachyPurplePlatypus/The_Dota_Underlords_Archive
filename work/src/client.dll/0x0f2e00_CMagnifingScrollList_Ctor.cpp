// src: RTTI (.?AVCMagnifingScrollList@panorama@@) + str "AllowOversized"
// client.dll:0x0f2e00 (614 B) - panorama::CMagnifingScrollList::CMagnifingScrollList
// client.dll:0x0f30b0 (332 B) - panorama::CMagnifingScrollList::~CMagnifingScrollList
#define PANORAMA_GAME_INLINE_NEW
#include <stddef.h>
#include <stdint.h>
#include <functional>
#include "source2/tier0_memalloc.h"
#include "source2/panorama_event.h"
#include "source2/panorama_panel2d.h"
#include "source2/tier1/utlvector.h"

extern panorama::CPanoramaSymbol g_SymMagnifingScrollListType;               // src: client.dll:0x10a886c
extern panorama::CPanoramaSymbol g_Event_ScrollList_104c1e8;                // src: client.dll:0x104c1e8
extern panorama::CPanoramaSymbol g_Event_ScrollList_104c1ec;                // src: client.dll:0x104c1ec
extern panorama::CPanoramaSymbol g_Event_DACMagnifingScrollListLoadVisible; // src: client.dll:0x10a8870
extern panorama::CPanoramaSymbol g_Event_ScrollList_104ce20;                // src: client.dll:0x104ce20

namespace panorama {

class CScrollListItemHolder {
public:
    virtual ~CScrollListItemHolder();
};

// guess: struct name; self-initializing pair (+0x2c, +0x30) matching shipped store order before m_fnCallback.
struct ScrollListRange2C {
    uint32_t m_unLimit;   // +0x00 (0x800000)
    int32_t m_nOffset;    // +0x04 (0)
    ScrollListRange2C() : m_unLimit(0x800000), m_nOffset(0) {}
};

class CMagnifingScrollList : public CPanel2D {
public:
    CMagnifingScrollList(CPanel2D* pParent, const char* pchPanelID);
    virtual ~CMagnifingScrollList() override;

    static bool OnEvent104c1e8(IUIPanel* pPanel);               // src: client.dll:0x0f4920
    static bool OnEvent104c1ec(IUIPanel* pPanel);               // src: client.dll:0x0f4940
    static bool OnLoadVisiblePanels(IUIPanel* pPanel);          // src: client.dll:0x0f4440
    static bool OnEvent104ce20(IUIPanel* pPanel);               // src: client.dll:0x0f3880

    CPanel2D* m_pContentPanel;                  // +0x20 (created via CPanel2D(this, nullptr, true))
    int32_t m_nField28;                         // +0x28
    ScrollListRange2C m_range2C;                // +0x2c..+0x34 (0x800000, 0)
    bool m_bField34;                            // +0x34 (true)
    std::function<void()> m_fnCallback;         // +0x38..+0x78 (0x40 bytes, _Impl at +0x70)
    void* m_pField78;                           // +0x78
    CScrollListItemHolder* m_pField80;          // +0x80 (deleted in dtor)
    int32_t m_nField88;                         // +0x88
    CUtlVector<void*> m_vecField90;             // +0x90..+0xa8
    uint64_t m_aFieldA8[2];                     // +0xa8..+0xb8
    CUtlVector<void*> m_vecFieldB8;             // +0xb8..+0xd0
};
static_assert(offsetof(CMagnifingScrollList, m_fnCallback) == 0x38, "m_fnCallback");
static_assert(offsetof(CMagnifingScrollList, m_pField78) == 0x78, "m_pField78");
static_assert(offsetof(CMagnifingScrollList, m_vecField90) == 0x90, "m_vecField90");
static_assert(offsetof(CMagnifingScrollList, m_vecFieldB8) == 0xb8, "m_vecFieldB8");
static_assert(sizeof(CMagnifingScrollList) == 0xd0, "CMagnifingScrollList size");

template <typename... Args>
inline void RegisterTypeEventHandler(CPanoramaSymbol symEvent, CPanoramaSymbol symType, bool (*pfn)(Args...)) {
    if (g_pUIEngine) {
        g_pUIEngine->RegisterPanelTypeEventHandler(symEvent, symType, UtlMakeDelegate(pfn), false);
    }
}

CMagnifingScrollList::CMagnifingScrollList(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID)
    , m_nField28(0)
    , m_bField34(true)
    , m_pField78(nullptr)
    , m_pField80(nullptr)
    , m_nField88(0)
{
    m_pPanel->Unk_66(true);
    m_pContentPanel = new CPanel2D(this, nullptr, true);
    m_pContentPanel->m_pPanel->SetVisible(false);
    m_pPanel->RegisterForReadyEvents(true);
    if (!g_pUIEngine->HaveEventHandlersRegisteredForType(g_SymMagnifingScrollListType)) {
        RegisterTypeEventHandler(g_Event_ScrollList_104c1e8, g_SymMagnifingScrollListType, &CMagnifingScrollList::OnEvent104c1e8);
        RegisterTypeEventHandler(g_Event_ScrollList_104c1ec, g_SymMagnifingScrollListType, &CMagnifingScrollList::OnEvent104c1ec);
        RegisterTypeEventHandler(g_Event_DACMagnifingScrollListLoadVisible, g_SymMagnifingScrollListType, &CMagnifingScrollList::OnLoadVisiblePanels);
        RegisterTypeEventHandler(g_Event_ScrollList_104ce20, g_SymMagnifingScrollListType, &CMagnifingScrollList::OnEvent104ce20);
    }
    m_pPanel->SetAttribute("AllowOversized", 1);
}

CMagnifingScrollList::~CMagnifingScrollList() {
    delete m_pField80;
}

} // namespace panorama
