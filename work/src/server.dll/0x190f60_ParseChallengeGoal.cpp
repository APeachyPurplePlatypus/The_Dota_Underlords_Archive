// src: disasm and strings; server.dll:0x190f60 / client.dll:0x685d00 (ParseChallengeGoal, 651 B x2;
//      str "Goal found in Challenge ID: %u config %u without a goal number", "without reward data",
//      "with an unexpected required progress: %u", "Failed to parse rewards for Challenge ID: %u config %u")

#include <algorithm>

#include "source2/dac_event_challenges.h"
#include "source2/dac_item_event_definition.h"
#include "source2/tier1/fmtstr.h"

static void AppendError(CUtlString* pError, const char* pszMessage) {
    pError->Append(pszMessage);
    pError->Append('\n');
}

// src: server.dll:0x18fe90 / client.dll:0x684aa0 (guess: name; reads numeric KV3 member or "$var" lookup)
uint32_t GetMemberNumber(KeyValues3* pKV, const CKV3MemberName& name, KeyValues3* pVariables);

static const uint32_t k_nMaxRequiredProgress = 1000000;

// src: server.dll:0x190f60 / client.dll:0x685d00 (guess: name)
bool ParseChallengeGoal(DACChallengeConfig_t* pConfig, KeyValues3* pKV, CDACEventDefinition* pEvent,
                        KeyValues3* pVariables, CUtlString* pError) {
    if (!pKV->FindMemberStatic(0xd19f0da0, "goal")) {
        AppendError(pError, CFmtStr1024("Goal found in Challenge ID: %u config %u without a goal number",
                                        pConfig->m_nChallengeID, pConfig->m_nConfig));
        return false;
    }
    KeyValues3* pReward = pKV->FindMemberStatic(0xe5dfef16, "reward");
    if (!pReward) {
        AppendError(pError, CFmtStr1024("Goal found in Challenge ID: %u config %u without reward data",
                                        pConfig->m_nChallengeID, pConfig->m_nConfig));
        return false;
    }

    EventChallengeGoal_t* pGoal = pConfig->m_vecGoals.AddToTailGetPtr();
    pGoal->m_nRequiredProgress = GetMemberNumber(pKV, CKV3MemberName(0xd19f0da0, "goal"), pVariables);
    if (pGoal->m_nRequiredProgress == 0 || pGoal->m_nRequiredProgress > k_nMaxRequiredProgress) {
        AppendError(pError, CFmtStr1024("Goal found in challenge ID: %u config %u with an unexpected required progress: %u",
                                        pConfig->m_nChallengeID, pConfig->m_nConfig, pGoal->m_nRequiredProgress));
        return false;
    }
    if (!pEvent->ParseRewards(pReward, &pGoal->m_rewards, pVariables, pError)) {
        AppendError(pError, CFmtStr1024("Failed to parse rewards for Challenge ID: %u config %u",
                                        pConfig->m_nChallengeID, pConfig->m_nConfig));
        return false;
    }
    std::sort(pConfig->m_vecGoals.begin(), pConfig->m_vecGoals.end());
    return true;
}
