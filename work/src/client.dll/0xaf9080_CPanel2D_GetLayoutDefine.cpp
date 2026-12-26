// FUN_00af9080; src: panorama.lib CPanel2D member (callers pass names such as "ContextMenuFadoutTime" @ 0xcd1460 and
// convert the result with V_atof). Area panorama.
extern "C" __declspec(dllimport) double V_atof(const char* pszStr); // src: imp:tier0.dll!V_atof

#include "../../include/source2/panorama/iuilayoutmanager.h"
#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0xaf9080
const char* CPanel2D::GetLayoutDefine(const char* pchName)
{
    IUILayoutManager* pLayoutManager = UIEngine()->UILayoutManager();
    CPanoramaSymbol symLayoutFile = m_pPanel->GetLayoutFile();
    IUILayoutFile* pLayoutFile = pLayoutManager->GetLayoutFile(symLayoutFile);
    if (pLayoutFile)
        return pLayoutFile->GetDefine(pchName);
    return nullptr;
}

// client.dll:0xaf9100
float CPanel2D::GetLayoutDefineFloat(const char* pchName, float flDefault)
{
    const char* pchValue = GetLayoutDefine(pchName);
    if (pchValue)
        return (float)V_atof(pchValue);
    return flDefault;
}

} // namespace panorama
