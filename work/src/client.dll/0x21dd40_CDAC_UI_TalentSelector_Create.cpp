// src: RTTI (.?AVCDAC_UI_TalentSelector@@) + str "file://{resources}/layout/dac_ui_talent_selector.xml"
// client.dll:0x21dd40 (516 B) - CreatePanel_CDAC_UI_TalentSelector
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"

struct IUIPanelLayoutFindView {
    panorama::IUIPanel* FindChildInLayoutFile(const char* pszID) {
        using Fn = panorama::IUIPanel* (*)(IUIPanelLayoutFindView*, const char*);
        return (*reinterpret_cast<Fn**>(this))[48](this, pszID); // slot 48 (+0x180)
    }
};

extern panorama::CPanoramaSymbol g_Event_TalentSelector_10a9550; // src: client.dll:0x10a9550
extern panorama::CPanoramaSymbol g_Event_TalentSelector_10a9558; // src: client.dll:0x10a9558
extern panorama::CPanoramaSymbol g_Event_TalentSelector_10a8f20; // src: client.dll:0x10a8f20
extern panorama::CPanoramaSymbol g_Event_TalentSelector_10a9554; // src: client.dll:0x10a9554
extern panorama::CPanoramaSymbol g_Event_TalentSelector_10a8fac; // src: client.dll:0x10a8fac

// guess: struct name matching CUtlVector layout at +0x30 with +0x28 m_Size field zeroed in ctor body.
struct TalentSelectorVec {
    int32_t m_nCount;           // +0x28
    int32_t m_nReserved;        // +0x2c
    int32_t m_nAllocationCount; // +0x30
    int32_t m_nGrowSize;        // +0x34
    void* m_pMemory;            // +0x38
    void* m_pElements;          // +0x40
    TalentSelectorVec() : m_nAllocationCount(0) {
        m_nCount = 0;
        m_pMemory = nullptr;
        m_pElements = nullptr;
    }
};

class CDAC_UI_TalentSelector : public panorama::CPanel2D {
public:
    CDAC_UI_TalentSelector(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_TalentSelector() override;

    bool OnEvent10a9550(); // src: client.dll:0x21ece0
    bool OnEvent10a9558(); // src: client.dll:0x21e5f0
    bool OnEvent10a9554(); // src: client.dll:0x21eec0
    bool OnEvent10a8fac(); // src: client.dll:0x21ef30

    panorama::CPanel2D* m_pTalentOptions; // +0x20 child "TalentOptions"
    TalentSelectorVec m_vecTalents;       // +0x28..+0x48
};
static_assert(offsetof(CDAC_UI_TalentSelector, m_pTalentOptions) == 0x20, "CDAC_UI_TalentSelector::m_pTalentOptions");
static_assert(sizeof(CDAC_UI_TalentSelector) == 0x48, "CDAC_UI_TalentSelector size");

inline void BLoadLayoutWrapper(panorama::CPanel2D* pThis, const char* pszFile, bool bOverride, bool bPartial) {
    pThis->m_pPanel->LoadLayout(pszFile, bOverride, bPartial);
}

inline CDAC_UI_TalentSelector::CDAC_UI_TalentSelector(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_pTalentOptions(nullptr)
{
    BLoadLayoutWrapper(this, "file://{resources}/layout/dac_ui_talent_selector.xml", false, false);
    panorama::IUIPanel* pChild = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("TalentOptions");
    m_pTalentOptions = pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
    RegisterEventHandler(g_Event_TalentSelector_10a9550, this, this, &CDAC_UI_TalentSelector::OnEvent10a9550);
    RegisterEventHandler(g_Event_TalentSelector_10a9558, this, this, &CDAC_UI_TalentSelector::OnEvent10a9558);
    RegisterForUnhandledEvent(g_Event_TalentSelector_10a8f20, this, &CDAC_UI_TalentSelector::OnEvent10a9558);
    RegisterForUnhandledEvent(g_Event_TalentSelector_10a9554, this, &CDAC_UI_TalentSelector::OnEvent10a9554);
    RegisterForUnhandledEvent(g_Event_TalentSelector_10a8fac, this, &CDAC_UI_TalentSelector::OnEvent10a8fac);
    OnEvent10a9558();
}

panorama::CPanel2D* CreatePanel_CDAC_UI_TalentSelector(const char* pchPanelID, panorama::IUIPanel* pParent) {
    return new CDAC_UI_TalentSelector(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
