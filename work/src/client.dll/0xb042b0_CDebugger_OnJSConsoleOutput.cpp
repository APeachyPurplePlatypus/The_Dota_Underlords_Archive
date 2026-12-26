// src: event name from the registration in the constructor client.dll:0xb01890; class from RTTI (.?AVCDebugger@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debugger.h"
#include "../../include/source2/tier1/fmtstr.h"

namespace panorama {

// client.dll:0xb042b0
bool CDebugger::OnJSConsoleOutput(const CPanelPtr<IUIPanel>& hContextPanel, const char* pchText) {
    CLabel* pConsole = static_cast<CLabel*>(ToPanel2D(m_pPanel->FindChildTraverse("JSConsoleText")));
    pConsole->SetTextLimit(2, 30000);

    IUIPanel* pContextPanel = hContextPanel.GetUIPanel();
    if (m_hConsoleContext.GetUIPanel() != pContextPanel) {
        if (pContextPanel) {
            const char* pchLayoutFile = hContextPanel.GetUIPanel() ? hContextPanel.GetUIPanel()->GetLayoutFile().String() : "-";
            pConsole->AppendText(CFmtStr1024(":context->%p->%s:\n", hContextPanel.GetUIPanel(), pchLayoutFile), 0);
        } else {
            pConsole->AppendText(":context->null->UIEngine Global:\n", 0);
        }
        m_hConsoleContext = hContextPanel.GetUIPanel();
    }
    pConsole->AppendText(pchText, 0);
    pConsole->AppendText("\n", 0);
    pConsole->m_pPanel->ScrollToBottom();
    return true;
}

} // namespace panorama
