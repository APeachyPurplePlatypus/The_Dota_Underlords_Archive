// src: RTTI .?AVCDAC_UI_Synergy_Capsule@@; str "NoValidKeywords", "Icon%d", "IconVisible", "ThreeIcons", "FourIcons" (client.dll:0x21bca0)
// Linked with /GL: only the link gives the two name buffers a stack slot each, the object file alone lets them share one.
#include "include/p3_dac_ui_factory_panels.h"
#include "include/p5_dac_ui_panels.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) void Msg(const char*, ...); // src: imp:tier0.dll!Msg

// guess: name. The same code as in the property handler of the capsule (client.dll:0x21bea0).
static inline void SetIconKeyword(CDAC_UI_Synergy_Icon_NoBars* pIcon, EUnitKeyword eKeyword) {
    const DAC_SynergyData_t* pSynergy = g_pDACGameManager->FindSynergyDefinition(eKeyword);
    if (pSynergy)
        pIcon->SwitchClass("keywordname", pSynergy->m_strKeywordName.Get());
    else
        Msg("WARNING: synergy icon with invalid keyword param %d\n", eKeyword);

    if (eKeyword != pIcon->m_eKeyword) {
        pIcon->SwitchClass("Style", CFmtStr("Style%d", eKeyword % 16 + 1));
        pIcon->m_eKeyword = eKeyword;
    }
}

// client.dll:0x21bca0 (512 B)
void CDAC_UI_Synergy_Capsule::SetKeywords(const CUtlVectorFixed<int32_t, 4>& vecKeywords, PlayerSlot_t playerSlot) {
    m_pPanel->SetHasClass("NoValidKeywords", vecKeywords.Count() == 0);
    for (int i = 0; i < 4; ++i) {
        const bool bHasKeyword = i < vecKeywords.Count();
        if (bHasKeyword) {
            if (!m_pIcons[i])
                m_pIcons[i] = new CDAC_UI_Synergy_Icon_NoBars(this, CFmtStr("Icon%d", i));
            SetIconKeyword(m_pIcons[i], static_cast<EUnitKeyword>(vecKeywords[i]));
            m_pIcons[i]->m_PlayerSlot = playerSlot;
        }
        if (m_pIcons[i])
            m_pIcons[i]->m_pPanel->SetHasClass("IconVisible", bHasKeyword);
    }
    m_pPanel->SetHasClass("ThreeIcons", vecKeywords.Count() == 3);
    m_pPanel->SetHasClass("FourIcons", vecKeywords.Count() == 4);
}
