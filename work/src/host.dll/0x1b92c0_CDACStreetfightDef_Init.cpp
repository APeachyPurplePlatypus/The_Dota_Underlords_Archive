// src: str "bot_personality", "vo", "underlord", "health", "difficulty", "bot_buying_disabled",
//      "bot_ignore_neutrals", "bot_ignore_units", "neutrals_count_for_cap", "ignore_cap",
//      "is_weekly", "player_brawny_kills", "bot_brawny_kills", "id", "rounds", "round",
//      "board_code", "level", "player_gold", "bot_gold", "bot_items"
//      CDACStreetfightDef::InitFromKeyValues (host.dll:0x1b92c0, 1391 B)
// guess: method name InitFromKeyValues.
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/dac_streetfight_def.h"
#include "source2/host_game_ops.h"
#include "source2/tier1/kv3.h"

// src: host.dll:0x1b92c0 (1391 B)
bool CDACStreetfightDef::InitFromKeyValues(KeyValues3* pKV, CInitializeUtils* pUtils) {
    m_pKV = pKV;
    m_pszName = pUtils->Slot0();

    m_nBotPersonality = pKV->GetMemberInt(CKV3MemberName(0x88beb9efu, "bot_personality"), -1);
    m_strVO = pKV->GetMemberStringRaw(CKV3MemberName(0x6a3a49cau, "vo"), "");
    m_unUnderlord = static_cast<uint8_t>(pKV->GetMemberInt(CKV3MemberName(0x54024ffeu, "underlord"), 0));
    m_nHealth = pKV->GetMemberInt(CKV3MemberName(0x9aa70a58u, "health"), 2);
    m_nDifficulty = pKV->GetMemberInt(CKV3MemberName(0x0b432660u, "difficulty"), 0);
    m_bBotBuyingDisabled = pKV->GetMemberBool(CKV3MemberName(0xec2a11c1u, "bot_buying_disabled"), false);
    m_bBotIgnoreNeutrals = pKV->GetMemberBool(CKV3MemberName(0x15d6ddb8u, "bot_ignore_neutrals"), true);
    m_bBotIgnoreUnits = pKV->GetMemberBool(CKV3MemberName(0x485552a0u, "bot_ignore_units"), false);
    m_bNeutralsCountForCap = pKV->GetMemberBool(CKV3MemberName(0x26c3eb68u, "neutrals_count_for_cap"), true);
    m_bIgnoreCap = pKV->GetMemberBool(CKV3MemberName(0x504af448u, "ignore_cap"), false);
    m_bIgnorePrestige = pKV->GetMemberBool(CKV3MemberName(0x96e79885u, "is_weekly"), false);
    m_nPlayerBrawnyKills = pKV->GetMemberInt(CKV3MemberName(0xea8bdf76u, "player_brawny_kills"), 6);
    m_nBotBrawnyKills = pKV->GetMemberInt(CKV3MemberName(0x2792929bu, "bot_brawny_kills"), 6);
    m_unID = static_cast<uint32_t>(pKV->GetMemberInt(CKV3MemberName(0x18be5e5fu, "id"), 0));
    pUtils->SetID(m_unID);

    KeyValues3* pRounds = pKV->FindMemberVal(CKV3MemberName(0xa97564e3u, "rounds"));
    if (pRounds) {
        for (int i = 0; i < pRounds->GetArrayElementCount(); ++i) {
            KeyValues3* pRoundKV = pRounds->GetArrayElementChecked(i);
            DACStreetfightRound& round = m_vecRounds[m_vecRounds.AddToTail()];
            round.m_nRound = pRoundKV->GetMemberInt(CKV3MemberName(0x95f7fcd9u, "round"), 0);
            round.m_pszBoardCode = pRoundKV->GetMemberStringRaw(CKV3MemberName(0xf4fea3a2u, "board_code"), nullptr);
            round.m_nLevel = pRoundKV->GetMemberInt(CKV3MemberName(0x4eba8b66u, "level"), 0);
            round.m_nPlayerGold = pRoundKV->GetMemberInt(CKV3MemberName(0x455d1bd4u, "player_gold"), 0);
            round.m_nBotGold = pRoundKV->GetMemberInt(CKV3MemberName(0xe4971126u, "bot_gold"), 0);
        }
    }

    KeyValues3* pBotItems = pKV->FindMemberVal(CKV3MemberName(0xe0067ac3u, "bot_items"));
    if (pBotItems) {
        for (int i = 0; i < pBotItems->GetArrayElementCount(); ++i) {
            m_vecBotItems.AddToTail(pBotItems->GetArrayElementChecked(i)->GetString(""));
        }
    }

    return true;
}
