// Reconstructed Source 2 Translation Unit: panorama_panel_factories_p23.cpp
// src: client.dll:0xb034c0, 0xb03560, 0xb075c0, 0xb90980, 0xb95550, 0xb955e0,
//      0xb95770, 0xb95890, 0xba8980, 0xbbb0d0, 0xbbb160.
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include "source2/panorama_panel_factories_p23.h"

namespace panorama {

CImagePanel* CreatePanel_Image(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CImagePanel(pParent ? static_cast<CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

CDebugInheritedStylesHeader* CreatePanel_DebugInheritedStylesHeader(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CDebugInheritedStylesHeader(pParent ? static_cast<CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

CDebugStyleSeparator* CreatePanel_DebugStyleSeparator(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CDebugStyleSeparator(pParent ? static_cast<CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

CHorizontalSplitter* CreatePanel_HorizontalSplitter(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CHorizontalSplitter(pParent ? static_cast<CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

CVerticalSplitter* CreatePanel_VerticalSplitter(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CVerticalSplitter(pParent ? static_cast<CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

CTabContents* CreatePanel_TabContents(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CTabContents(pParent ? static_cast<CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

CDebugIndividualStyleAlloc* CreatePanel_DebugIndividualStyle(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CDebugIndividualStyleAlloc(pParent ? static_cast<CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

CDebugPanel* CreatePanel_DebugPanel(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CDebugPanel(pParent ? static_cast<CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

CDebugStyleAnimationAlloc* CreatePanel_DebugStyleAnimation(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CDebugStyleAnimationAlloc(pParent ? static_cast<CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

} // namespace panorama

CTextInputDaisyGroup* CreatePanel_TextInputDaisyGroup(const char* pszId, panorama::IUIPanelFactoryParent* pParent) {
    return new CTextInputDaisyGroup(pParent ? static_cast<panorama::CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

CTextInputPickPanel* CreatePanel_TextInputPickPanel(const char* pszId, panorama::IUIPanelFactoryParent* pParent) {
    return new CTextInputPickPanel(pParent ? static_cast<panorama::CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}
