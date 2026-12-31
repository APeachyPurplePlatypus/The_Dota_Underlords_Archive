#include "source2/client_panorama_play_recommended_handlers.h"
#include "source2/client_dac_party.h"
#include "source2/client_dac_gcsystem.h"
#include "source2/client_dac_ui.h"
#include "source2/client_ui_main.h"
#include "source2/tier1/convar.h"

extern ConVar dac_recent_duos_matchmaking_type;
extern ConVar dac_recent_duos_teammate;

// src: guess - the Play page selection table at client.dll:0x0d4e6c.
enum PlayMode {
    Casual, SoloBots, Ranked = 3, PrivateLobby, TurboBots = 8, TurboCasual, TurboRanked,
    DuosCasual, DuosRanked, Classic
};

static void GetMatchModes(PlayMode selection, EDACMatchMode& match, EDACGameMode& game)
{
    switch (selection) {
    case Casual:       match = k_EDACMatchMode_Casual;       game = k_EDACGameMode_Normal; break;
    case Ranked:       match = k_EDACMatchMode_Ranked;       game = k_EDACGameMode_Normal; break;
    case PrivateLobby: match = k_EDACMatchMode_PrivateLobby; game = k_EDACGameMode_Normal; break;
    case SoloBots:     match = k_EDACMatchMode_SoloBot;      game = k_EDACGameMode_Normal; break;
    case TurboBots:    match = k_EDACMatchMode_SoloBot;      game = k_EDACGameMode_Turbo; break;
    case TurboCasual:  match = k_EDACMatchMode_Casual;       game = k_EDACGameMode_Turbo; break;
    case TurboRanked:  match = k_EDACMatchMode_Ranked;       game = k_EDACGameMode_Turbo; break;
    case DuosCasual:   match = k_EDACMatchMode_Casual;       game = k_EDACGameMode_Duos; break;
    case DuosRanked:   match = k_EDACMatchMode_Ranked;       game = k_EDACGameMode_Duos; break;
    case Classic:      match = k_EDACMatchMode_Casual;       game = k_EDACGameMode_Classic; break;
    default:           match = k_EDACMatchMode_Invalid;      game = k_EDACGameMode_Invalid; break;
    }
}

// src: guess - error token table at client.dll:0x0d4ea4.
enum PartyResult {
    Success, PlayersNotReady, TooFewPlayers, TooManySpectators, InvalidVersions, MismatchedVersions,
    RankedLocked, InvalidMatchMode, TooManyPlayers, TooManyPlayersOnTeam, UnableToFillTeam, InvalidTeam
};

static const char* PartyErrorToken(int result)
{
    switch (result) {
    case Success: return "";
    case PlayersNotReady: return "#DAC_PartyMM_PlayersNotReady";
    case TooFewPlayers: return "#DAC_PartyMM_TooFewPlayers";
    case TooManyPlayers: return "#DAC_PartyMM_TooManyPlayers";
    case TooManySpectators: return "#DAC_PartyMM_TooManySpectators";
    case InvalidVersions: return "#DAC_PartyMM_InvalidVersions";
    case MismatchedVersions: return "#DAC_PartyMM_MismatchedVersions";
    case RankedLocked: return "#DAC_PartyMM_PlayersNotUnlockedRanked";
    case InvalidMatchMode: return "#DAC_PartyMM_InvalidMatchMode";
    case TooManyPlayersOnTeam: return "#DAC_PartyMM_TooManyPlayersOnTeam";
    case UnableToFillTeam: return "#DAC_PartyMM_UnableToFillTeam";
    case InvalidTeam: return "#DAC_PartyMM_InvalidTeam";
    default: return "#DAC_PartyMM_GenericError";
    }
}

static unsigned CountPlayers(const CDACParty& party)
{
    unsigned players = 0;
    for (const auto& member : party.Obj().members()) {
        if (member.player_type() == CSODACParty::k_ePlayerType_Player)
            ++players;
    }
    return players;
}

static CDACClientGCSystem* GetDACClientGCSystem()
{
    return &g_DACClientGCSystem;
}

// src: guess - client.dll:0x0d4a20 updates Duos eligibility and the status shown on the Play button.
void CDAC_DB_Page_Play::RefreshDuosTeammate(CDACParty* party)
{
    constexpr uint32_t skipVersionCheckAppID = 1024290;
    const int matchmaking = dac_recent_duos_matchmaking_type.GetInt();
    EDACMatchMode match;
    EDACGameMode game;
    GetMatchModes(matchmaking == k_EDACMatchMode_Casual ? DuosCasual : DuosRanked, match, game);
    SetDialogVariableLocString("duos_desc", matchmaking == k_EDACMatchMode_Casual
        ? "#DAC_MatchTypeDescDuosCasual" : "#DAC_MatchTypeDescDuosRanked");

    // A solo player has no party object yet.
    const unsigned players = party ? CountPlayers(*party) : 1;
    const bool canUseBot = players == 1 && matchmaking == k_EDACMatchMode_Casual;
    m_pPanel->SetHasClass("DuosModeInParty", party != nullptr);
    m_pPanel->SetHasClass("CanHaveDuosBotPartner", canUseBot);

    const bool selectedBot = matchmaking == k_EDACMatchMode_Casual && dac_recent_duos_teammate.GetInt() == 1;
    auto* playButton = g_pDACUIMain->m_pPlayButton;

    if (!party) {
        if (canUseBot) {
            if (selectedBot) {
                m_duosState = Ready;
            } else {
                m_duosState = NeedBuddy;
                playButton->SetDialogVariableLocString("duos_state", "DAC_MatchTypeNameDuosState_NeedBuddyOrBot");
            }
        } else {
            m_duosState = NoParty;
            playButton->SetDialogVariableLocString("duos_state", "#DAC_MatchTypeNameDuosState_NoParty");
        }
    } else {
        unsigned botsNeeded = 0;
        const int result = party->CheckMatchmaking(match, game, 0, GetDACClientGCSystem()->GetClientVersion(),
            g_pDACEngineAppId->GetAppID() != skipVersionCheckAppID, &botsNeeded);
        if (result == Success) {
            if (canUseBot && !selectedBot) {
                m_duosState = NeedBuddy;
                playButton->SetDialogVariableLocString("duos_state", "DAC_MatchTypeNameDuosState_NeedBuddyOrBot");
            } else if (botsNeeded > 0 && players > 1) {
                m_bPartyWithBots = true;
                m_duosState = Ready;
                playButton->SetDialogVariableLocString("duos_state", "#DAC_MatchTypeNameDuosState_PartyWithBots");
            } else {
                m_bPartyWithBots = false;
                m_duosState = Ready;
            }
        } else {
            switch (result) {
            case PlayersNotReady:
                m_duosState = NotReady;
                SwitchClass("DuoPartyState", "DuoPartyState_NotReady");
                SetDialogVariableLocString("duos_state", "#DAC_MatchTypeNameDuosState_NotReady");
                break;
            case TooFewPlayers:
                m_duosState = NeedBuddy;
                SetDialogVariableLocString("duos_state", "#DAC_MatchTypeNameDuosState_NeedBuddy");
                break;
            case TooManyPlayers:
                m_duosState = InvalidParty;
                SwitchClass("DuoPartyState", "DuoPartyState_ExcessBuddies");
                SetDialogVariableLocString("duos_state", "#DAC_MatchTypeNameDuosState_ExcessBuddies");
                break;
            case TooManyPlayersOnTeam:
                m_duosState = InvalidParty;
                SwitchClass("DuoPartyState", "DuoPartyState_ExcessBuddies");
                SetDialogVariableLocString("duos_state", "#DAC_MatchTypeNameDuosState_TooManyPlayersOnTeam");
                break;
            case UnableToFillTeam:
                m_duosState = InvalidParty;
                SwitchClass("DuoPartyState", "DuoPartyState_ExcessBuddies");
                SetDialogVariableLocString("duos_state", "#DAC_MatchTypeNameDuosState_CantFillTeams");
                break;
            default:
                m_duosState = InvalidParty;
                SwitchClass("DuoPartyState", "DuoPartyState_ExcessBuddies");
                SetDialogVariableLocString("duos_state", PartyErrorToken(result));
                break;
            }
        }
    }
    FUN_000d3750();
}
