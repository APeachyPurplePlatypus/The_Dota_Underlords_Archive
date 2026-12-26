// src: RTTI CDAC_UI_Synergy_Icon, client.dll:0x21acb0
#include "include/p8_dac_ui_panels.h"
#include "source2/panorama/parsed_panel_property.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/tier1/fmtstr.h"
#include <stdlib.h>
#include <string.h>

extern "C" __declspec(dllimport) void Msg(const char*, ...);

// src: guess - slot 25 applies synergy attributes, refreshing the panel on changes.
bool CDAC_UI_Synergy_Icon::BSetProperties(const CUtlVector<panorama::ParsedPanelProperty_t>& vecProperties)
{
    using panorama::CPanoramaSymbol;
    static CPanoramaSymbol keyword("keyword");
    static CPanoramaSymbol iconStyle("iconstyle");
    static CPanoramaSymbol noTooltip("notooltip");
    static CPanoramaSymbol unitCount("unitcount");
    static CPanoramaSymbol highlightNextUnit("highlightnextunit");
    static CPanoramaSymbol benchUnitCount("benchunitcount");

    bool success = true;
    for (const auto& prop : vecProperties) {
        if (prop.m_Name == iconStyle) {
            const char* style = prop.m_pchValue;
            if (!strcmp(style, "circle") || !strcmp(style, "icon")) {
                if (m_nStyle != 0) {
                    m_nStyle = 0;
                    m_pPanel->Unk_334();
                }
            } else if (!strcmp(style, "levels") && m_nStyle != 1) {
                m_nStyle = 1;
                m_pPanel->Unk_334();
            }
        } else if (prop.m_Name == keyword) {
            auto value = static_cast<EUnitKeyword>(atoi(prop.m_pchValue));
            const auto* synergy = g_pDACGameManager->FindSynergyDefinition(value);
            if (synergy)
                SwitchClass("keywordname", synergy->m_strKeywordName.Get());
            else
                Msg("WARNING: synergy icon with invalid keyword param %d\n", value);

            if (value != m_eKeyword) {
                SwitchClass("Style", CFmtStr("Style%d", value % 16 + 1));
                m_eKeyword = value;
                m_pPanel->Unk_334();
            }
        } else if (prop.m_Name == unitCount) {
            int count = atoi(prop.m_pchValue);
            if (m_nSynergyLevel != count) {
                m_nSynergyLevel = count;
                m_pPanel->Unk_334();
            }
        } else if (prop.m_Name == benchUnitCount) {
            int count = atoi(prop.m_pchValue);
            if (m_nUnitCount != count) {
                m_nUnitCount = count;
                m_pPanel->Unk_334();
            }
        } else if (prop.m_Name == noTooltip) {
            bool enabled = atoi(prop.m_pchValue) <= 0;
            if (m_bTooltipEnabled != enabled) {
                m_bTooltipEnabled = enabled;
                m_pPanel->Unk_334();
            }
        } else if (prop.m_Name == highlightNextUnit) {
            bool highlight = atoi(prop.m_pchValue) > 0;
            if (m_bHighlighted != highlight) {
                m_bHighlighted = highlight;
                m_pPanel->Unk_334();
            }
        }
    }
    if (!CPanel2D::BSetProperties(vecProperties))
        success = false;
    return success;
}
