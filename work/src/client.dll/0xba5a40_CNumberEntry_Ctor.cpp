// src: RTTI (.?AVCNumberEntry@panorama@@ in client.dll), str "file://{resources}/layout/number_entry.xml"
// Reconstructed panorama::CNumberEntry::CNumberEntry (client.dll:0xba5a40, 517 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symNumberEntry;  // src: client.dll:0x104d2a4
extern CPanoramaSymbol g_symNumEventB;    // src: client.dll:0x104d298
extern CPanoramaSymbol g_symNumEventC;    // src: client.dll:0x104d29c
extern CPanoramaSymbol g_symTextEntryChg; // src: client.dll:0x104ceec

class CTextEntry : public CPanel2D {
public:
    uint8_t m_bReserved20[0x148];
    bool m_bField168; // +0x168
};

bool OnNumberEntryEventB(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xba64f0
bool OnNumberEntryEventC(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xba64d0

class CNumberEntry : public CPanel2D {
public:
    CNumberEntry(CPanel2D* pParent, const char* pchPanelID);
    ~CNumberEntry() override;

    bool OnTextEntryChanged(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xba6510

    CTextEntry* m_pTextEntry;       // +0x20
    CPanel2D* m_pIncrementButton;   // +0x28
    CPanel2D* m_pDecrementButton;   // +0x30
    int32_t m_nMin;                 // +0x38
    int32_t m_nMax;                 // +0x3c
    int32_t m_nStep;                // +0x40
    int32_t m_nValue;               // +0x44
    bool m_bField48;                // +0x48
};

// client.dll:0xba5a40 (517 B)
CNumberEntry::CNumberEntry(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID),
      m_nMin(0),
      m_nMax(1000000),
      m_nStep(1),
      m_nValue(0),
      m_bField48(false) {
    m_pPanel->BLoadLayout("file://{resources}/layout/number_entry.xml", false, false);

    m_pTextEntry = static_cast<CTextEntry*>(FindChildInLayoutFile("TextEntry"));
    m_pIncrementButton = FindChildInLayoutFile("IncrementButton");
    m_pDecrementButton = FindChildInLayoutFile("DecrementButton");

    if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symNumberEntry)) {
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symNumEventB, g_symNumberEntry, UtlMakeDelegate(&OnNumberEntryEventB), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symNumEventC, g_symNumberEntry, UtlMakeDelegate(&OnNumberEntryEventC), false);
        }
    }

    m_pTextEntry->m_bField168 = true;

    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symTextEntryChg, m_pTextEntry, UtlMakeDelegate(this, &CNumberEntry::OnTextEntryChanged));
    }

    m_pPanel->SetAcceptsInput(true);
}

} // namespace panorama
