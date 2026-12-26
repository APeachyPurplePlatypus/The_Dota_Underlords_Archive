// src: RTTI CDAC_UI_Synergy_Capsule, client.dll:0x21bea0 (slot 79).
// Link with --protobuf-obj dac_gamemessages for the generated EUnitKeyword_IsValid switch.
#include "include/p3_dac_ui_factory_panels.h"
#include "source2/panorama/parsed_panel_property.h"
#include "include/p5_dac_ui_panels.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) void Msg(const char*, ...);
extern "C" int atoi(const char*);
bool EUnitKeyword_IsValid(int value); // src: dac_gamemessages.proto

// src: guess - set up the four child synergy icons from keyword attributes.
bool CDAC_UI_Synergy_Capsule::SetKeywordsFromProperties(const CUtlVector<panorama::ParsedPanelProperty_t>& vecProperties)
{
    bool success = true;
    static panorama::CPanoramaSymbol keyword1("keyword1");
    static panorama::CPanoramaSymbol keyword2("keyword2");
    static panorama::CPanoramaSymbol keyword3("keyword3");
    static panorama::CPanoramaSymbol keyword4("keyword4");
    static panorama::CPanoramaSymbol noTooltip("notooltip");

    int keywords[4] = {};
    for (const auto& prop : vecProperties) {
        if (prop.m_Name == keyword1)
            keywords[0] = atoi(prop.m_pchValue);
        else if (prop.m_Name == keyword2)
            keywords[1] = atoi(prop.m_pchValue);
        else if (prop.m_Name == keyword3)
            keywords[2] = atoi(prop.m_pchValue);
        else if (prop.m_Name == keyword4)
            keywords[3] = atoi(prop.m_pchValue);
    }

    for (int i = 0; i < 4; ++i) {
        auto* icon = m_pIcons[i];
        if (!icon || !EUnitKeyword_IsValid(keywords[i]))
            continue;

        EUnitKeyword keyword = static_cast<EUnitKeyword>(keywords[i]);
        const auto* synergy = g_pDACGameManager->FindSynergyDefinition(keyword);
        if (synergy)
            icon->SwitchClass("keywordname", synergy->m_strKeywordName.Get());
        else
            Msg("WARNING: synergy icon with invalid keyword param %d\n", keyword);

        if (keyword != icon->m_eKeyword) {
            icon->SwitchClass("Style", CFmtStr("Style%d", keyword % 16 + 1));
            icon->m_eKeyword = keyword;
        }
        m_pIcons[i]->AddClass("IconVisible");
    }
    if (!CPanel2D::BSetProperties(vecProperties))
        success = false;
    return success;
}
