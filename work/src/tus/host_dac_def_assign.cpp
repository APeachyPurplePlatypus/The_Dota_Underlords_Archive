// Link-time (/GL) group: copy assignment of the DAC definitions, the loaders of abilities, modifiers
// and bots, and the float-list reader.
// src: RTTI .?AUDAC_AbilityData_t@@, .?AUDACItemDef@@, .?AUDAC_ModifierData_t@@, .?AUDAC_SynergyData_t@@, .?AUDAC_WaveData_t@@,
//      .?AUDACUnitDef@@ (host.dll:0x1d9710..0x1dab70); str "maxLevel", "hypeCost", "animationlength" (host.dll:0x1b3920);
//      RTTI .?AUDAC_BotData_t@@, .?AUDAC_BotDifficulty_t@@, str "isPersonality", "botsPB" (host.dll:0x1b9a10, 0x1ba0f0).
// src: guess - LoadDACDef, ReadNumber, ReadIntsPerLevel, ReadFloatsPerLevel, ReadIntArray, ReadFloatArray (descriptive names).
//
// CUtlVector<int32_t>/<float>::SetCountNonDestructively (host.dll:0x1bafe0) has 95 call sites: operator= and the definition loaders.
// Control link without LoadDACDef and ReadFloatsPerLevel: operator= is its only user, it is expanded there, and 0x1d9e70, 0x1da6b0
// and 0x1dab70 no longer match.
#include "source2/dac_ability_data.h"
#include "source2/dac_bot_data.h"
#include "source2/dac_definitions.h"
#include "source2/dac_modifier_data.h"
#include "source2/host_game_ops.h"
#include "source2/tier1/kv3.h"

DAC_AbilityData_t& DAC_AbilityData_t::operator=(const DAC_AbilityData_t& other) = default;    // host.dll:0x1d9710 (961 B)
DACItemDef& DACItemDef::operator=(const DACItemDef& other) = default;                         // host.dll:0x1d9ae0 (899 B)
DAC_ModifierData_t& DAC_ModifierData_t::operator=(const DAC_ModifierData_t& other) = default; // host.dll:0x1d9e70 (1,668 B)
DAC_SynergyData_t& DAC_SynergyData_t::operator=(const DAC_SynergyData_t& other) = default;    // host.dll:0x1da6b0 (863 B)
DAC_WaveData_t& DAC_WaveData_t::operator=(const DAC_WaveData_t& other) = default;             // host.dll:0x1daa10 (345 B)
DACUnitDef& DACUnitDef::operator=(const DACUnitDef& other) = default;                         // host.dll:0x1dab70 (2,442 B)

// src: public Source 2 SDK tier1/keyvalues3.h, KV3Type_t
enum KV3Type_t : uint8_t {
    KV3_TYPE_BOOL = 2,
    KV3_TYPE_INT = 3,
    KV3_TYPE_UINT = 4,
    KV3_TYPE_DOUBLE = 5,
    KV3_TYPE_STRING = 6,
    KV3_TYPE_ARRAY = 8,
};

void LoadUtlStringVectorFromKV3(CUtlVector<CUtlString>& vecOut, KeyValues3* pKV); // host.dll:0x1b1190 (work/src/server.dll/0x20ede0_LoadUtlStringVectorFromKV3.cpp)
bool ReadIntArray(const KeyValues3* pArray, int nCount, int32_t* pOut); // host.dll:0x2817b0
void ReadFloatArray(const KeyValues3* pArray, int nCount, float* pOut); // host.dll:0x2813b0

template <class NUMBER>
static inline NUMBER ReadNumber(const KeyValues3* pValue) {
    uint8_t eType = pValue->GetType();
    if (eType == KV3_TYPE_BOOL)
        return static_cast<NUMBER>(pValue->m_bValue);
    if (eType == KV3_TYPE_INT)
        return static_cast<NUMBER>(pValue->m_nInt64);
    if (eType == KV3_TYPE_UINT)
        return static_cast<NUMBER>(pValue->m_nValue);
    if (eType == KV3_TYPE_DOUBLE)
        return static_cast<NUMBER>(pValue->m_flDouble);
    if (eType == KV3_TYPE_STRING)
        return static_cast<NUMBER>(V_atofloat64(pValue->GetStringWithDefault("")));
    return 0;
}

// Expanded in every loader (first use here host.dll:0x1b3b03).
static inline void ReadIntsPerLevel(CUtlVector<int32_t>* pLevels, const KeyValues3* pValue) {
    if (!pValue) {
        pLevels->RemoveAll();
        return;
    }
    if (pValue->GetType() == KV3_TYPE_ARRAY) {
        pLevels->SetCountNonDestructively(pValue->GetArrayElementCount());
        ReadIntArray(pValue, pValue->GetArrayElementCount(), pLevels->Base());
        return;
    }
    pLevels->SetCountNonDestructively(1);
    (*pLevels)[0] = ReadNumber<int32_t>(pValue);
}

// host.dll:0x1b1020 (365 B), called only by the loaders of units, abilities, items and modifiers and placed right in front of them.
// Matches in this link too; its row belongs to work/src/tus/tier1_kv3_readfloatvec.cpp.
void ReadFloatsPerLevel(CUtlVector<float>* pLevels, const KeyValues3* pValue) {
    if (!pValue) {
        pLevels->RemoveAll();
        return;
    }
    if (pValue->GetType() == KV3_TYPE_ARRAY) {
        pLevels->SetCountNonDestructively(pValue->GetArrayElementCount());
        ReadFloatArray(pValue, pValue->GetArrayElementCount(), pLevels->Base());
        return;
    }
    pLevels->SetCountNonDestructively(1);
    (*pLevels)[0] = ReadNumber<float>(pValue);
}

// src: host.dll:0x1b3920 (1,762 B, 4 chunks)
bool LoadDACDef(DAC_AbilityData_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils) {
    pDef->m_pKVData = pKV;
    pDef->m_pszAbilityName = pUtils->Slot0();
    pDef->m_nAbilityID = pDef->m_pKVData->GetMemberInt(CKV3MemberName(0x18be5e5fu, "id"), 0);
    pUtils->SetID(static_cast<uint32_t>(pDef->m_nAbilityID)); // the slot takes 64 bits; the shipped code zero-extends (0x1b396e)

    pDef->m_nMaxLevel = pDef->m_pKVData->GetMemberInt(CKV3MemberName(0x0e0515dau, "maxLevel"), 0);
    pDef->m_bHidden = pDef->m_pKVData->GetMemberBool(CKV3MemberName(0x244342dau, "hidden"), false);
    pDef->m_bHideIfDisabled = pDef->m_pKVData->GetMemberBool(CKV3MemberName(0xc8a23c2au, "hide_if_disabled"), false);
    pDef->m_bThreeStar = pDef->m_pKVData->GetMemberBool(CKV3MemberName(0x1830bc7bu, "three_star"), false);
    pDef->m_bStub = pDef->m_pKVData->GetMemberBool(CKV3MemberName(0x1a9a22cdu, "stub"), false);
    pDef->m_bUltimate = pDef->m_pKVData->GetMemberBool(CKV3MemberName(0xc3ebfe01u, "ultimate"), false);
    pDef->m_bDisabled = pDef->m_pKVData->GetMemberBool(CKV3MemberName(0x6c39af4au, "disabled"), false);
    pDef->m_bStealable = pDef->m_pKVData->GetMemberBool(CKV3MemberName(0x89fad80fu, "stealable"), true);
    pDef->m_pszClassName = pDef->m_pKVData->GetMemberStringRaw(CKV3MemberName(0xe163ed8cu, "castAnimation"), "");

    ReadIntsPerLevel(&pDef->m_vecCastRange, pDef->m_pKVData->FindMemberVal(CKV3MemberName(0x90f7c08cu, "castRange")));
    ReadFloatsPerLevel(&pDef->m_vecCastPoint, pDef->m_pKVData->FindMemberVal(CKV3MemberName(0xed840a91u, "castPoint")));
    ReadFloatsPerLevel(&pDef->m_vecCooldown, pDef->m_pKVData->FindMemberVal(CKV3MemberName(0xfec90d22u, "cooldown")));
    ReadIntsPerLevel(&pDef->m_vecManaCost, pDef->m_pKVData->FindMemberVal(CKV3MemberName(0x89198736u, "manaCost")));
    ReadIntsPerLevel(&pDef->m_vecDamage, pDef->m_pKVData->FindMemberVal(CKV3MemberName(0xf9cc4497u, "hypeCost")));
    ReadFloatsPerLevel(&pDef->m_vecChannelTime, pDef->m_pKVData->FindMemberVal(CKV3MemberName(0x7118b33du, "channelTime")));
    ReadFloatsPerLevel(&pDef->m_vecAnimationLength, pDef->m_pKVData->FindMemberVal(CKV3MemberName(0xb0a4a5eau, "animationlength")));

    pDef->m_vecPrecache.RemoveAll();
    KeyValues3* pPrecache = pDef->m_pKVData->FindMemberVal(CKV3MemberName(0x351234aeu, "precache"));
    if (!pPrecache)
        return true;

    int nResourceCount = pPrecache->GetArrayElementCount();
    KeyValues3** ppResourceNames = pPrecache->GetArrayBase();
    for (int i = 0; i < nResourceCount; ++i)
        pDef->m_vecPrecache.AddToTail(ppResourceNames[i]->GetStringWithDefault(""));
    return true;
}

// host.dll:0x1b6fa0 (2,379 B)
bool LoadDACDef(DAC_ModifierData_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils) {
    pDef->m_strKeyName = pUtils->Slot0();

    LoadUtlStringVectorFromKV3(pDef->m_vecName, pKV->FindMemberVal(CKV3MemberName(0x70e8f456u, "name")));
    LoadUtlStringVectorFromKV3(pDef->m_vecIcon, pKV->FindMemberVal(CKV3MemberName(0x23c9fe91u, "icon")));
    LoadUtlStringVectorFromKV3(pDef->m_vecModelName, pKV->FindMemberVal(CKV3MemberName(0x91d96578u, "modelName")));
    LoadUtlStringVectorFromKV3(pDef->m_vecSoundName, pKV->FindMemberVal(CKV3MemberName(0xe59783a2u, "soundName")));
    ReadIntsPerLevel(&pDef->m_vecModelSkin, pKV->FindMemberVal(CKV3MemberName(0xf3357faau, "modelSkin")));
    ReadFloatsPerLevel(&pDef->m_vecModelScale, pKV->FindMemberVal(CKV3MemberName(0x5e2132abu, "modelScale")));
    LoadUtlStringVectorFromKV3(pDef->m_vecProjectileName, pKV->FindMemberVal(CKV3MemberName(0xfc0fc669u, "projectileName")));
    LoadUtlStringVectorFromKV3(pDef->m_vecActivityOverride, pKV->FindMemberVal(CKV3MemberName(0x83a45c4cu, "activityOverride")));
    ReadIntsPerLevel(&pDef->m_vecInvisible, pKV->FindMemberVal(CKV3MemberName(0x4b8a6f79u, "invisible")));
    ReadIntsPerLevel(&pDef->m_vecRenderOutlineOnly, pKV->FindMemberVal(CKV3MemberName(0x4e6777f4u, "renderOutlineOnly")));
    ReadIntsPerLevel(&pDef->m_vecTeamInvisible, pKV->FindMemberVal(CKV3MemberName(0x00e8f0b5u, "team_invisible")));
    ReadIntsPerLevel(&pDef->m_vecFrozen, pKV->FindMemberVal(CKV3MemberName(0x62dd1dc9u, "frozen")));
    ReadIntsPerLevel(&pDef->m_vecPriority, pKV->FindMemberVal(CKV3MemberName(0x33631172u, "priority")));
    ReadIntsPerLevel(&pDef->m_vecHideHealthBar, pKV->FindMemberVal(CKV3MemberName(0xd4e706dau, "hideHealthBar")));

    KeyValues3* pPrecache = pKV->FindMemberVal(CKV3MemberName(0x351234aeu, "precache"));
    if (!pPrecache)
        return true;

    for (int i = 0; i < pPrecache->GetArrayElementCount(); ++i)
        pDef->m_vecPrecache.AddToTail(pPrecache->GetArrayElementChecked(i)->GetStringWithDefault(""));
    return true;
}

// src: protobuf enum EDACAIType (dac_gcmessages_common.proto) and its generated range check
static inline bool EDACAIType_IsValid(int value) {
    switch (value) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30:
        case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42:
        case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55:
            return true;
        default:
            return false;
    }
}

// host.dll:0x1b9a10 (1,748 B, 3 chunks)
bool LoadDACDef(DAC_BotData_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils) {
    pDef->m_pszName = pUtils->Slot0();
    pDef->m_nID = pKV->GetMemberInt(CKV3MemberName(0x18be5e5fu, "id"), 0);
    if (pDef->m_nID == 0 || !EDACAIType_IsValid(pDef->m_nID))
        return false;

    pUtils->SetID(pDef->m_nID);
    pDef->m_pKeyValues = pKV;

    pDef->m_bAllowCombines = pKV->GetMemberBool(CKV3MemberName(0xbcbccd32u, "allowCombines"), pDef->m_bAllowCombines);
    pDef->m_bAllowLevel3 = pKV->GetMemberBool(CKV3MemberName(0xb09e4b0fu, "allowLevel3"), pDef->m_bAllowLevel3);
    pDef->m_bFollowRandomBoughtSynergies = pKV->GetMemberBool(CKV3MemberName(0x93e9ff98u, "followRandomBoughtSynergies"), pDef->m_bFollowRandomBoughtSynergies);
    pDef->m_bSellObsolete = pKV->GetMemberBool(CKV3MemberName(0xd6775487u, "sellObsolete"), pDef->m_bSellObsolete);
    pDef->m_bKeepCombineds = pKV->GetMemberBool(CKV3MemberName(0x496ea98bu, "keepCombineds"), pDef->m_bKeepCombineds);
    pDef->m_bAllowRerolls = pKV->GetMemberBool(CKV3MemberName(0x6d385521u, "allowRerolls"), pDef->m_bAllowRerolls);
    pDef->m_bCareAboutDupes = pKV->GetMemberBool(CKV3MemberName(0x5f03af31u, "careAboutDupes"), pDef->m_bCareAboutDupes);
    pDef->m_nMaxLevelToBuy = pKV->GetMemberInt(CKV3MemberName(0xbcd2a935u, "maxLevelToBuy"), pDef->m_nMaxLevelToBuy);
    pDef->m_nMaxUnitTier = pKV->GetMemberInt(CKV3MemberName(0x3ef01df3u, "maxUnitTier"), pDef->m_nMaxUnitTier);
    pDef->m_nMaxTierForLevel3 = pKV->GetMemberInt(CKV3MemberName(0xed88b26du, "maxTierForLevel3"), pDef->m_nMaxTierForLevel3);
    pDef->m_nMaxToTakeToLevel3 = pKV->GetMemberInt(CKV3MemberName(0x5e311d0fu, "maxToTakeToLevel3"), pDef->m_nMaxToTakeToLevel3);
    pDef->m_bIsPersonality = pKV->GetMemberBool(CKV3MemberName(0x239ab6d3u, "isPersonality"), pDef->m_bIsPersonality);

    if (pDef->m_bIsPersonality) {
        KeyValues3* pPersonalities = pKV->FindMemberVal(CKV3MemberName(0x9e10c924u, "personalities"));
        if (pPersonalities) {
            for (int i = 0; i < pPersonalities->GetArrayElementCount(); ++i)
                pDef->m_vecPersonalities.AddToTail(ReadNumber<int32_t>(pPersonalities->GetArrayElementChecked(i)));
        }
    }

    KeyValues3* pNames = pKV->FindMemberVal(CKV3MemberName(0x06ec1c0du, "names"));
    if (pNames) {
        for (int i = 0; i < pNames->GetArrayElementCount(); ++i)
            pDef->m_vecNames.AddToTail(pNames->GetArrayElementChecked(i)->GetStringWithDefault(""));
    }

    KeyValues3* pUnderlords = pKV->FindMemberVal(CKV3MemberName(0x41eea3c9u, "underlords"));
    if (pUnderlords) {
        for (int i = 0; i < pUnderlords->GetArrayElementCount(); ++i)
            pDef->m_vecUnderlords.AddToTail(static_cast<uint8_t>(ReadNumber<int32_t>(pUnderlords->GetArrayElementChecked(i))));
    }

    return true;
}

// host.dll:0x1ba0f0 (894 B, 3 chunks)
bool LoadDACDef(DAC_BotDifficulty_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils) {
    pDef->m_pszName = pUtils->Slot0();
    pDef->m_nID = pKV->GetMemberInt(CKV3MemberName(0x18be5e5fu, "id"), 0);
    pUtils->SetID(pDef->m_nID);
    pDef->m_pKeyValues = pKV;

    KeyValues3* pBots = pKV->FindMemberVal(CKV3MemberName(0x4bcdd301u, "bots"));
    if (pBots) {
        for (int i = 0; i < pBots->GetArrayElementCount(); ++i) {
            int32_t nBotID = ReadNumber<int32_t>(pBots->GetArrayElementChecked(i));
            if (nBotID > 0)
                pDef->m_vecBots.AddToTail(nBotID);
        }
    }

    KeyValues3* pBotsPB = pKV->FindMemberVal(CKV3MemberName(0x0f4c9946u, "botsPB"));
    if (pBotsPB) {
        for (int i = 0; i < pBotsPB->GetArrayElementCount(); ++i) {
            int32_t nBotID = ReadNumber<int32_t>(pBotsPB->GetArrayElementChecked(i));
            if (nBotID > 0)
                pDef->m_vecBotsPB.AddToTail(nBotID);
        }
    }

    return true;
}
