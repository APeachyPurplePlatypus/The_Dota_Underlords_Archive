// src: RTTI (.?AVCDebugStyleBlock@panorama@@ in client.dll)
//      str "file://{resources}/layout/debugstyleblock.xml", "Selector", "PropertySection"
// Reconstructed panorama::CDebugStyleBlock::CDebugStyleBlock (client.dll:0xb91790, 516 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include "source2/panorama/debug_style_block.h"

namespace panorama {

extern CPanoramaSymbol g_symTextEntrySubmit; // src: client.dll:0x104cee8
extern CPanoramaSymbol g_symTextEntryUpdate; // src: client.dll:0x104ceec
extern CPanoramaSymbol g_symActivated; // src: client.dll:0x104c120
extern CPanoramaSymbol g_symInputFocusLost; // src: client.dll:0x104c134

template <class... Args>
inline CUtlAbstractDelegate MakeStyleBlockDelegate(CDebugStyleBlock* pThis, bool (CDebugStyleBlock::*pfn)(Args...)) {
    union {
        bool (CDebugStyleBlock::*m_pfn)(Args...);
        struct {
            void* m_pCode;
            ptrdiff_t m_nAdj;
        } m_Parts;
    } cast;
    cast.m_pfn = pfn;
    return CUtlAbstractDelegate(pThis->AdjustDelegateThis(), cast.m_Parts.m_pCode);
}

// client.dll:0xb91790 (516 B)
CDebugStyleBlock::CDebugStyleBlock(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID),
      CDefaultInputCapture(),
      m_Location(),
      m_hNameSuggestions(),
      m_hValueSuggestions(),
      m_vecErrorRows() {
    m_bRowsChanged = false;
    m_nField30 = 0;
    m_pPanel->BLoadLayout("file://{resources}/layout/debugstyleblock.xml", false, false);
    m_pSelector = FindChildInLayoutFile("Selector");
    m_pPropertySection = FindChildInLayoutFile("PropertySection");

    if (IUIEngine* pEngine = UIEngine()) {
        pEngine->RegisterEventHandler(
            g_symTextEntrySubmit, this, MakeStyleBlockDelegate(this, &CDebugStyleBlock::OnTextEntrySubmit));
    }
    if (IUIEngine* pEngine = UIEngine()) {
        pEngine->RegisterEventHandler(
            g_symTextEntryUpdate, this, MakeStyleBlockDelegate(this, &CDebugStyleBlock::OnTextEntryUpdate));
    }
    if (IUIEngine* pEngine = UIEngine()) {
        pEngine->RegisterEventHandler(
            g_symActivated, this, MakeStyleBlockDelegate(this, &CDebugStyleBlock::OnActivated));
    }
    if (IUIEngine* pEngine = UIEngine()) {
        pEngine->RegisterEventHandler(
            g_symInputFocusLost, this, MakeStyleBlockDelegate(this, &CDebugStyleBlock::OnInputFocusLost));
    }
}

} // namespace panorama
