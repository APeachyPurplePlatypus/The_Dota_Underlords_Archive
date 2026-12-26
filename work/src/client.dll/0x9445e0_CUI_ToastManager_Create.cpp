// src: RTTI (.?AVCUI_ToastManager@@) + client.dll:0x9445e0 (486 B)
// CUI_ToastManager factory + inlined constructor
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"

struct IUIEnginePanelEventView {
    bool BIsPanelTypeRegistered(panorama::CPanoramaSymbol symPanelType) {
        using Fn = bool (*)(IUIEnginePanelEventView*, panorama::CPanoramaSymbol);
        return (*reinterpret_cast<Fn**>(this))[48](this, symPanelType); // slot 48 (+0x180)
    }
    void RegisterEventHandlerForPanelType(
        panorama::CPanoramaSymbol symEvent,
        panorama::CPanoramaSymbol symPanelType,
        const panorama::CUtlAbstractDelegate* pDelegate,
        bool bUnk) {
        using Fn = void (*)(IUIEnginePanelEventView*,
                            panorama::CPanoramaSymbol,
                            panorama::CPanoramaSymbol,
                            const panorama::CUtlAbstractDelegate*,
                            bool);
        (*reinterpret_cast<Fn**>(this))[49](this, symEvent, symPanelType, pDelegate, bUnk); // slot 49 (+0x188)
    }
};

struct IUIPanelToastView {
    void SetSlotA58(bool bValue) {
        using Fn = void (*)(IUIPanelToastView*, bool);
        (*reinterpret_cast<Fn**>(this))[331](this, bValue); // slot 331 (+0xa58)
    }
};

extern panorama::CPanoramaSymbol g_PanelType_ToastManager_10c9c68; // src: client.dll:0x10c9c68
extern panorama::CPanoramaSymbol g_Event_Toast_10c9c6c;            // src: client.dll:0x10c9c6c
extern panorama::CPanoramaSymbol g_Event_Toast_104c1e8;            // src: client.dll:0x104c1e8
extern panorama::CPanoramaSymbol g_Event_Toast_10c9c70;            // src: client.dll:0x10c9c70

template <class T, typename... Args>
inline void RegisterPanelTypeEvent(
    panorama::CPanoramaSymbol symEvent,
    panorama::CPanoramaSymbol symPanelType,
    bool (T::*pfnHandler)(Args...)) {
    if (g_pUIEngine) {
        panorama::CUtlAbstractDelegate del = panorama::UtlMakeDelegate(static_cast<T*>(nullptr), pfnHandler);
        reinterpret_cast<IUIEnginePanelEventView*>(g_pUIEngine)->RegisterEventHandlerForPanelType(
            symEvent, symPanelType, &del, false);
    }
}

class CUI_ToastManager : public panorama::CPanel2D {
public:
    CUI_ToastManager(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CUI_ToastManager() override {}

    bool OnEvent_10c9c6c();                      // src: client.dll:0x9455e0
    bool OnEvent_104c1e8();                      // src: client.dll:0x9456a0
    bool OnEvent_10c9c70(const void* pPanelPtr); // src: client.dll:0x945600

    int32_t m_nField20; // +0x20
    float m_flField24;  // +0x24
    int32_t m_nField28; // +0x28
    int32_t m_nField2c; // +0x2c
    int32_t m_nField30; // +0x30
    bool m_bField34;    // +0x34
    float m_flField38;  // +0x38
    bool m_bField3c;    // +0x3c
    bool m_bField3d;    // +0x3d
};
static_assert(sizeof(CUI_ToastManager) == 0x40, "CUI_ToastManager size");

CUI_ToastManager::CUI_ToastManager(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_nField20(0)
    , m_flField24(5.0f)
    , m_nField28(0)
    , m_nField2c(3)
    , m_nField30(0)
    , m_bField34(false)
    , m_flField38(0.3f)
    , m_bField3c(false)
    , m_bField3d(false)
{
    if (!reinterpret_cast<IUIEnginePanelEventView*>(g_pUIEngine)->BIsPanelTypeRegistered(g_PanelType_ToastManager_10c9c68)) {
        RegisterPanelTypeEvent(g_Event_Toast_10c9c6c, g_PanelType_ToastManager_10c9c68, &CUI_ToastManager::OnEvent_10c9c6c);
        RegisterPanelTypeEvent(g_Event_Toast_104c1e8, g_PanelType_ToastManager_10c9c68, &CUI_ToastManager::OnEvent_104c1e8);
        RegisterPanelTypeEvent(g_Event_Toast_10c9c70, g_PanelType_ToastManager_10c9c68, &CUI_ToastManager::OnEvent_10c9c70);
    }
    reinterpret_cast<IUIPanelToastView*>(m_pPanel)->SetSlotA58(true);
}

// src: RTTI (.?AVCUI_ToastManager@@) - panel factory at client.dll:0x9445e0
panorama::CPanel2D* CreatePanel_CUI_ToastManager(const char* pchPanelID, panorama::IUIPanel* pParent) {
    return new CUI_ToastManager(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
