// src: guess - client.dll:0x93b930 loads a custom layout and applies its target panel parameters.
#include "../../include/source2/client_ui_custom_layout_panel.h"

extern "C" __declspec(dllimport) void Msg(const char* format, ...);

bool CCustomLayoutLoader::LoadLayoutFile(const char* pszLayout, const char* pszParameters) {
    if (!m_TargetPanel.Get())
        return false;

    const bool layoutChanged = !m_LayoutFile.IsEqual_CaseSensitive(pszLayout);
    const bool parametersChanged = layoutChanged || !m_ParameterText.IsEqual_CaseSensitive(pszParameters);
    if (!layoutChanged && !parametersChanged)
        return true;

    m_LayoutFile = pszLayout;
    m_ParameterText = pszParameters;

    if (parametersChanged) {
        for (const Parameter& parameter : m_Parameters)
            SetTargetParameter(parameter.name.Get(), "");
        m_Parameters.RemoveAll();
    }

    if (layoutChanged)
        m_TargetPanel.Get()->m_pPanel->BLoadLayout(pszLayout, true, false);

    if (parametersChanged && pszParameters && *pszParameters) {
        ParseLayoutParameters(pszParameters, m_Parameters);
        for (const Parameter& parameter : m_Parameters) {
            SetTargetParameter(parameter.name.Get(), parameter.value.Get());
            Msg("Set target panel parameter \"%s\" to the value \"%s\"\n", parameter.name.Get(), parameter.value.Get());
        }
    }
    return true;
}
