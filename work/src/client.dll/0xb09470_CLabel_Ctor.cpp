// src: RTTI .?AVCLabel@panorama@@, client.dll:0xb09470
#include "source2/panorama_panel2d.h"
#include "source2/tier1/utldelegate.h"

namespace panorama {

extern CPanoramaSymbol g_symLabel; // src: client.dll:0x104ba6c
extern CPanoramaSymbol g_symTextBufferChanged; // src: guess - client.dll:0x104c12c
extern CPanoramaSymbol g_symMouseLeft; // src: guess - client.dll:0x104c148
extern CPanoramaSymbol g_symSelectionMenu; // src: guess - client.dll:0x104ba68
extern CPanoramaSymbol g_symFindLongestStringForLocVariable; // src: client.dll:0x104ba94

// CLabel has two bases. The delegate needs FastDelegate's multiple-inheritance adjustment.
template <typename Method>
static void RegisterLabelHandler(const CPanoramaSymbol& event, Method handler) {
    if (IUIEngine* engine = UIEngine()) {
        union {
            void (utldelegate::GenericClass::*method)();
            void* address;
        } code;
        void* object = utldelegate::SimplifyMemFunc<sizeof(Method)>::Convert(
            static_cast<CLabel*>(nullptr), handler, code.method);
        engine->RegisterPanelTypeEventHandler(event, g_symLabel, CUtlAbstractDelegate(object, code.address), false);
    }
}

CLabel::CLabel(CPanel2D* pParent, const char* pszID)
    : CPanel2D(pParent, pszID), m_Text{false, nullptr}, m_HTML{false, nullptr} {
    m_bUnk70 = true;
    m_bAllowTextSelection = false;
    m_pTextLayout = nullptr;
    m_flLayoutWidth = m_flLayoutHeight = 0.0f;
    m_bTextChanged = true;
    m_flContentWidth = m_flContentHeight = 0.0f;
    m_flUIScaleX = m_flUIScaleY = 0.0f;
    m_nMaxTextLength = -1;
    m_eTextLimitMode = 0;
    m_pHoverRange = nullptr;
    m_pMouseDownRange = nullptr;
    m_pvecLinkEvents = nullptr;
    m_pvecMouseOverEvents = nullptr;
    m_pvecMouseOutEvents = nullptr;
    m_pvecContextMenuEvents = nullptr;
    m_flMouseX = m_flMouseY = 0.0f;
    m_bMouseDown = false;
    m_bSelectionDirty = false;
    m_nSelectionStart = m_nSelectionEnd = -1;
    m_nUnkE8 = 4;
    m_eTextType = 1;
    m_nUnk100 = 0;
    m_flShrinkLimit = 0.0f;

    if (UIEngine()->HaveEventHandlersRegisteredForType(g_symLabel))
        return;
    RegisterLabelHandler(g_symTextBufferChanged, &CLabel::OnTextBufferChanged);
    RegisterLabelHandler(g_symMouseLeft, &CLabel::OnMouseLeft);
    RegisterLabelHandler(g_symSelectionMenu, &CLabel::OnSelectionMenu);
    RegisterLabelHandler(g_symFindLongestStringForLocVariable, &CLabel::OnFindLongestStringForLocVariable);
}

} // namespace panorama
