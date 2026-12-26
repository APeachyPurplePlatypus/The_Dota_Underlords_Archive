// src: RTTI CDAC_UI_Rank_Icon, client.dll:0x1e1910
#include "include/p3_dac_ui_factory_panels.h"
#include "source2/panorama/parsed_panel_property.h"
#include <stdlib.h>
#include <string.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*);

// src: guess - slot 25 parses rank attributes before delegating to CPanel2D.
bool CDAC_UI_Rank_Icon::BSetProperties(const CUtlVector<panorama::ParsedPanelProperty_t>& vecProperties) {
    using panorama::CPanoramaSymbol;
    static CPanoramaSymbol majorRank("majorrank");
    static CPanoramaSymbol minorRank("minorrank");
    static CPanoramaSymbol leaderboardPosition("leaderboardposition");
    static CPanoramaSymbol iconStyle("iconstyle");
    static CPanoramaSymbol noTooltip("notooltip");
    static CPanoramaSymbol rankType("ranktype");
    static CPanoramaSymbol hideMinorRank("hideminorrank");

    bool success = true;
    for (const auto& property : vecProperties) {
        if (property.m_Name == iconStyle) {
            const char* style = property.m_pchValue;
            if (!strcmp(style, "standalone")) {
                m_eIconStyle = 0;
                m_pPanel->Unk_334();
            } else if (!strcmp(style, "miniprofile")) {
                m_eIconStyle = 1;
                m_pPanel->Unk_334();
            }
        } else if (property.m_Name == majorRank) {
            m_nMajorRank = atoi(property.m_pchValue);
        } else if (property.m_Name == minorRank) {
            m_nMinorRank = atoi(property.m_pchValue);
        } else if (property.m_Name == leaderboardPosition) {
            m_nLeaderboardPosition = atoi(property.m_pchValue);
        } else if (property.m_Name == noTooltip) {
            m_bShowTooltip = atoi(property.m_pchValue) <= 0;
            m_pPanel->Unk_334();
        } else if (property.m_Name == rankType) {
            if (!V_stricmp_fast(property.m_pchValue, "standard"))
                m_eRankType = 1;
            else if (!V_stricmp_fast(property.m_pchValue, "duos"))
                m_eRankType = 2;
            else if (!V_stricmp_fast(property.m_pchValue, "turbo"))
                m_eRankType = 3;
        } else if (property.m_Name == hideMinorRank) {
            m_bHideMinorRank = !strcmp(property.m_pchValue, "true");
        }
    }
    if (!CPanel2D::BSetProperties(vecProperties))
        success = false;
    return success;
}
