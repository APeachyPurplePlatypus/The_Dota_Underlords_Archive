// src: str "CDAC_UI_Scoreboard::UpdatePoster", "pPlayerAvatar" (client.dll:0x1f70d0), "%s%u", "player_slot" (0x1fa910),
//      "Alliances", "Alliance%d", "keywordname" (0x1f76e0). Linked with /GL and dac_gamemessages: 0x1fa910 does not read "this",
//      and its callers do not pass it.
#include "dac_gamemessages.pb.h"
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/client_dac_ui_scoreboard.h"
#include "source2/client_dac_ui_player_avatar.h"
#include "include/p8_dac_ui_panels.h"
#include "source2/panorama/panel_children.h"
#include "source2/tier0/dbg.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) void Msg(const char*, ...); // src: imp:tier0.dll!Msg

#define SCOREBOARD_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\panorama\\dac_ui_scoreboard.cpp"

// guess: name. The same code as in the property handler of the icon (client.dll:0x21acb0).
static inline void SetIconKeyword(CDAC_UI_Synergy_Icon* pIcon, EUnitKeyword eKeyword) {
    const DAC_SynergyData_t* pSynergy = g_pDACGameManager->FindSynergyDefinition(eKeyword);
    if (pSynergy)
        pIcon->SwitchClass("keywordname", pSynergy->m_strKeywordName.Get());
    else
        Msg("WARNING: synergy icon with invalid keyword param %d\n", eKeyword);

    if (eKeyword != pIcon->m_eKeyword) {
        pIcon->SwitchClass("Style", CFmtStr("Style%d", eKeyword % 16 + 1));
        pIcon->m_eKeyword = eKeyword;
        pIcon->m_pPanel->Unk_334();
    }
}

// src: the forwarder CPanel2D::FindChild of the public SDK panel2d.h, which the shared header does not have yet
static inline panorama::CPanel2D* FindChild(panorama::CPanel2D* pParent, const char* pszName) {
    panorama::IUIPanel* pChild = pParent->m_pPanel->FindChild(pszName);
    return pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
}

// client.dll:0x1fa910 (323 B)
panorama::CPanel2D* CDAC_UI_Scoreboard::FindOrCreatePlayerPanel(panorama::CPanel2D* pContainer, const char* pszName, const PlayerInfo_t& player) {
    for (panorama::CPanel2D* pChild : panorama::PanelChildren<panorama::CPanel2D>{pContainer}) {
        if (pChild->m_pPanel->GetAttribute("player_slot", 0) == player.player_slot())
            return pChild;
    }
    panorama::CPanel2D* pPanel = ::new panorama::CPanel2D(pContainer, CFmtStr("%s%u", pszName, player.player_slot()));
    pPanel->m_pPanel->LoadLayoutSnippet(pszName);
    pPanel->m_pPanel->SetAttribute("player_slot", player.player_slot());
    pPanel->m_pPanel->SetAttribute("account_id", player.account_id());
    return pPanel;
}

// client.dll:0x1f70d0 (457 B), does not match yet: the null value and the unit of GetUnderlord use each other's register (rsi, rbp).
// It is here because 0x1fa910 has more than one caller; with UpdateAlliances alone the link expands it.
void CDAC_UI_Scoreboard::UpdatePoster(const PlayerInfo_t& player) {
    AssertAt(m_pPosterContainer, SCOREBOARD_FILE, 440);
    panorama::CPanel2D* pPoster = FindOrCreatePlayerPanel(m_pPosterContainer, "Poster", player);

    bool bOldRound;
    const Round_t* pRound = FindRound(player, m_nSelectedRound, &bOldRound);
    if (!pRound)
        return;
    pPoster->m_pPanel->SetHasClass("IsOldRound", bOldRound);

    const UnderlordID_t underlordID = GetUnderlord(*pRound);
    panorama::IUIPanel* pAvatarPanel = pPoster->m_pPanel->FindChildInLayoutFileRequired("PlayerAvatar");
    CDAC_UI_PlayerAvatar* pPlayerAvatar = pAvatarPanel ? static_cast<CDAC_UI_PlayerAvatar*>(pAvatarPanel->ClientPtr()) : nullptr;
    AssertAt(pPlayerAvatar, SCOREBOARD_FILE, 452);
    pPlayerAvatar->SetUnderlord(underlordID, player.player_slot(), player.lobby_team());
}

// client.dll:0x1f76e0 (757 B)
void CDAC_UI_Scoreboard::UpdateAlliances(const PlayerInfo_t& player) {
    panorama::CPanel2D* pAlliances = FindOrCreatePlayerPanel(m_pAlliancesContainer, "Alliances", player);

    bool bOldRound;
    const Round_t* pRound = FindRound(player, m_nSelectedRound, &bOldRound);
    if (!pRound)
        return;
    pAlliances->m_pPanel->SetHasClass("IsOldRound", bOldRound);

    for (int nKeyword = EUnitKeyword_MIN; nKeyword <= EUnitKeyword_MAX; ++nKeyword) {
        const DAC_SynergyData_t* pSynergy = g_pDACGameManager->FindSynergyDefinition(nKeyword);
        if (!pSynergy)
            continue;

        CDAC_UI_Synergy_Icon* pIcon = static_cast<CDAC_UI_Synergy_Icon*>(FindChild(pAlliances, CFmtStr("Alliance%d", nKeyword)));
        if (!pIcon) {
            pIcon = ::new CDAC_UI_Synergy_Icon(pAlliances, CFmtStr("Alliance%d", nKeyword));
            SetIconKeyword(pIcon, static_cast<EUnitKeyword>(nKeyword));
            if (pIcon->m_nStyle != 1) {
                pIcon->m_nStyle = 1;
                pIcon->m_pPanel->Unk_334();
            }
        }

        int nUnitCount = 0;
        for (uint32_t unLevelID : pRound->synergies()) {
            const int nLevel = pSynergy->m_vecLevelIDs.Find(unLevelID);
            if (nLevel != -1) {
                nUnitCount = pSynergy->m_vecUnitCount[nLevel];
                break;
            }
        }
        if (pIcon->m_nSynergyLevel != nUnitCount) {
            pIcon->m_nSynergyLevel = nUnitCount;
            pIcon->m_pPanel->Unk_334();
        }
        pIcon->m_pPanel->SetHasClass("Visible", nUnitCount != 0);
    }
}
