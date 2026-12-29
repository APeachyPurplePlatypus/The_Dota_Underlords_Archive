// src: game/host/dac/dac_gamedefinitions.cpp
//      host.dll:0x1b48d0 (DACPuzzleDef::ParseModelOverrides, 797 B, 3 chunks; guess: name)
//      host.dll:0x1b4bf0 (DACPuzzleDef::ParseAndBindAvailableContent, 740 B, 3 chunks; str "DACPuzzleDef::ParseAndBindAvailableContent")
//      host.dll:0x1b5a60 (DACPuzzleDef::ParseAndBindSetup, 757 B, 3 chunks; guess: name)
// Reconstructed Source 2 Translation Unit: puzzle definition KV3 rebind/parse helpers.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, flags=["/Ob3", "/d2OptimizeMagicStatics-", "/fp:fast", "/volatileMetadata-", "/Iwork/include", "/Iwork/protos/gen", "/Iwork/vendor/protobuf-3.5.1/src"]).

#include <string.h>

#include "source2/dac_puzzle_def.h"
#include "source2/tier0/dbg.h"
#include "source2/tier1/kv3.h"

extern "C" {
__declspec(dllimport) void __cdecl LoggingSystem_Log(int nChannel, int nSeverity, const char* pszMsg, ...);
}

extern int g_nLogChannel_DAC; // src: host.dll:0x3b5b48

// Range-for adapters over KeyValues3 table members (matches Source 2 KV3 table iteration); guess: names
struct KV3NamedMember_t {
    const char* m_pszName;
    KeyValues3* m_pVal;
};

struct KV3NamedMemberRange {
    KeyValues3* m_pKV;

    struct Iterator {
        KeyValues3* m_pKV;
        int m_nIndex;
        mutable KeyValues3* m_pCurVal;
        mutable const char* m_pszCurName;

        bool operator!=(const Iterator& other) const {
            if (m_nIndex == other.m_nIndex)
                return false;
            m_pCurVal = m_pKV->GetMemberByIndex(m_nIndex);
            m_pszCurName = m_pKV->GetMemberNameEx(m_nIndex).m_pszName;
            return true;
        }
        void operator++() { ++m_nIndex; }
        KV3NamedMember_t operator*() const { return { m_pszCurName, m_pCurVal }; }
    };

    Iterator begin() const { return { m_pKV, 0, nullptr, nullptr }; }
    Iterator end() const { return { m_pKV, m_pKV->GetMemberCount(), nullptr, nullptr }; }
};

struct KV3MemberPairRange {
    KeyValues3* m_pKV;

    struct Iterator {
        KeyValues3* m_pKV;
        int m_nIndex;

        bool operator!=(const Iterator& other) const { return m_pKV != other.m_pKV || m_nIndex != other.m_nIndex; }
        void operator++() { ++m_nIndex; }
        KV3MemberPair_t operator*() const {
            KeyValues3* pVal = m_pKV->GetMemberByIndex(m_nIndex);
            return KV3MemberPair_t(m_pKV->GetMemberNameEx(m_nIndex), pVal);
        }
    };

    Iterator begin() const { return { m_pKV, 0 }; }
    Iterator end() const { return { m_pKV, m_pKV->GetMemberCount() }; }
};

// src: host.dll:0x1b48d0 (797 B, 3 chunks); guess: name
void DACPuzzleDef::ParseModelOverrides() {
    m_vecRewards.RemoveAll();
    KeyValues3* pOverrides = m_pKVData->FindMemberStatic(0xab970f9au, "model_overrides");
    if (!pOverrides)
        return;

    for (auto entry : KV3NamedMemberRange{ pOverrides }) {
        KeyValues3* pSubKV = entry.m_pVal;
        if (pSubKV->GetType() != 8 || pSubKV->GetArrayElementCount() != 2) {
            if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
                LoggingSystem_Log(g_nLogChannel_DAC, 2, "Invalid model override when loading puzzle\n");
            }
            continue;
        }
        DACPuzzleDetail::PuzzleRewardPair overridePair;
        overridePair.m_First = reinterpret_cast<uint64_t>(pSubKV->GetArrayElementChecked(0)->GetStringWithDefault(""));
        overridePair.m_Second = reinterpret_cast<uint64_t>(pSubKV->GetArrayElementChecked(1)->GetStringWithDefault(""));
        m_vecRewards.AddToTail(overridePair);
        m_vecModifiers.AddToTail(reinterpret_cast<void*>(overridePair.m_Second));
    }
}

// src: host.dll:0x1b4bf0 (740 B, 3 chunks); str "DACPuzzleDef::ParseAndBindAvailableContent"
void DACPuzzleDef::ParseAndBindAvailableContent() {
    m_vecAvailableAlliances.RemoveAll();
    m_vecAvailableUnits.RemoveAll();
    KeyValues3* pContent = m_pKVData->FindMemberStatic(0x96252aadu, "available_content");
    if (!pContent)
        return;

    for (auto entry : KV3MemberPairRange{ pContent }) {
        if (strcmp(entry.m_Name.m_pszName, "AvailableUnits") == 0) {
            AssertAt(m_vecAvailableAlliances.IsEmpty(), "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\host\\dac\\dac_gamedefinitions.cpp", 597);
            static_cast<CUtlVector<void*>&>(m_vecAvailableAlliances) = ParseAvailableAlliances(entry);
            AssertAt(m_vecAvailableUnits.IsEmpty(), "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\host\\dac\\dac_gamedefinitions.cpp", 600);
            static_cast<CUtlVector<void*>&>(m_vecAvailableUnits) = ParseAvailableUnits(entry);
        } else {
            if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
                LoggingSystem_Log(g_nLogChannel_DAC, 2, "Unknown available content type in PuzzleDef '%s'\n", m_pszName);
            }
            break;
        }
    }
}

// src: host.dll:0x1b5a60 (757 B, 3 chunks); guess: name
void DACPuzzleDef::ParseAndBindSetup() {
    m_vecSetups.PurgeAndDeleteElements();
    KeyValues3* pSetup = m_pKVData->FindMemberStatic(0x76ab691du, "setup");
    if (!pSetup)
        return;

    for (auto entry : KV3NamedMemberRange{ pSetup }) {
        if (strcmp(entry.m_pszName, "add_owned_items") == 0) {
            m_vecSetups.AddToTail(ParseSetupAddOwnedItems(entry.m_pVal));
        } else if (strcmp(entry.m_pszName, "add_owned_units") == 0) {
            m_vecSetups.AddToTail(ParseSetupAddOwnedUnits(entry.m_pVal));
        } else if (strcmp(entry.m_pszName, "add_modifiers") == 0) {
            m_vecSetups.AddToTail(ParseSetupAddModifiers(entry.m_pVal));
        } else {
            if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
                LoggingSystem_Log(g_nLogChannel_DAC, 2, "Unknown setup operation '%s' in PuzzleDef '%s'\n", entry.m_pszName, m_pszName);
            }
            break;
        }
    }
}
