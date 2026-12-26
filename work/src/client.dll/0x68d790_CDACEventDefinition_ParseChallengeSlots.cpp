// src: guess - KV3 loader second pass for event challenge slots (client.dll:0x68d790, server.dll:0x1990a0; str "Failed to load challenge slot %u with anme '%s'")

#include "source2/dac_event_challenges.h"
#include "source2/dac_item_event_definition.h"
#include "source2/tier1/fmtstr.h"

extern const char g_szKV3KeyID[3]; // src: client.dll:0xe16358 ("id")

#define MURMUR_TOLOWERU(c) (static_cast<uint32_t>(((c) >= 'A' && (c) <= 'Z') ? ((c) + 32) : (c)))

static inline CKV3MemberName MakeKV3MemberNameRuntime(const char (&szName)[3]) {
    const uint32_t m = 0x5bd1e995u;
    uint32_t h = 0x31415926u ^ 2u;
    h ^= static_cast<uint8_t>(MURMUR_TOLOWERU(szName[1])) << 8;
    h ^= static_cast<uint8_t>(MURMUR_TOLOWERU(szName[0]));
    h *= m;
    h ^= h >> 13;
    h *= m;
    h ^= h >> 15;
    return CKV3MemberName(h, szName);
}

static void AppendErrorLine(CUtlString* pError, const char* pszMessage) {
    pError->Append(pszMessage);
    pError->Append('\n');
}

bool CDACEventDefinition::ParseChallengeSlots(KeyValues3* pKV, CUtlString* pError) {
    KeyValues3* pSlot;
    for (KeyValues3::ArrayIter it = pKV->GetArrayIter(); it.GetCurrent(pSlot); it.Advance()) {
        const char* pszName = pSlot->GetMemberStringRaw(CKV3MemberName(0x70e8f456, "name"), "");
        EventChallengeSlotID_t nSlotID = pSlot->GetMemberInt(MakeKV3MemberNameRuntime(g_szKV3KeyID), 0);
        int iSlot = m_mapChallengeSlots.Find(nSlotID);
        if (iSlot == m_mapChallengeSlots.InvalidIndex()) {
            AppendErrorLine(pError, CFmtStr1024("Failed to find instance of slot %u with name '%s' when attempting to parse the slot body", nSlotID.m_nValue, pszName));
            return false;
        }
        if (!m_mapChallengeSlots[iSlot]->ParseBody(pSlot, this, pError)) {
            AppendErrorLine(pError, CFmtStr1024("Failed to load challenge slot %u with anme '%s'", nSlotID.m_nValue, pszName));
            return false;
        }
    }
    return true;
}
