#include "source2/client_dac_dialog_variable_handlers.h"
#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlsymbol.h"

// src: guess - register a dialog variable once per panel and discard stale panel handles.
void AddDialogVariablePanel(DialogVariablePanelVector_t& vecPanels, panorama::IUIPanel* pPanel, const char* pszVariable) {
    bool alreadyRegistered = false;
    for (int i = vecPanels.Count() - 1; i >= 0; --i) {
        const DialogVariablePanel_t& entry = vecPanels[i];
        if (!entry.m_pPanel.Get()) {
            vecPanels.FastRemove(i);
            continue;
        }

        const char* name = entry.m_strVariable.Get();
        const bool sameVariable = pszVariable == name || V_stricmp_fast(pszVariable, name) == 0;
        if (sameVariable && pPanel == entry.m_pPanel.Get()->UIPanel())
            alreadyRegistered = true;
    }

    if (alreadyRegistered)
        return;

    DialogVariablePanel_t entry;
    CPanelHandle handle;
    if (pPanel)
        handle = panorama::UIEngine()->GetPanelHandle(pPanel);
    else
        handle = g_InvalidPanelHandle;
    entry.m_pPanel.m_Handle = handle;
    entry.m_strVariable = pszVariable;
    vecPanels.AddToTail(entry);
}
