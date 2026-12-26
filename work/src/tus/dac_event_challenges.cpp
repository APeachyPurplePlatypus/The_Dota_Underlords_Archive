// src: disasm and strings; server.dll:0x197230, 0x1990a0, 0x199e40, 0x19c500, 0x19f6f0 / client.dll:0x68e570, 0x693c60 (KeyValues3 loader of the DAC event challenges)

#include "source2/dac_event_challenges.h"
#include "source2/dac_item_event_definition.h"
#include "source2/tier1/fmtstr.h"

// The member `name` of every table in the list that has one.
CUtlVector<KeyValues3*> CollectMembers(const CUtlVector<KeyValues3*>& tables, const CKV3MemberName& name) {
    CUtlVector<KeyValues3*> members;
    for (KeyValues3* pTable : tables) {
        KeyValues3* pMember = pTable->FindMemberStatic(name.m_nHash, name.m_pszName);
        if (pMember) {
            members.AddToTail(pMember);
        }
    }
    return members;
}

static void AppendErrorLine(CUtlString* pError, const char* pszMessage) {
    pError->Append(pszMessage);
    pError->Append('\n');
}

bool CDACEventDefinition::ParseCriteriaOrSet(KeyValues3* pKV, const CKV3MemberName& criteriaName, const CKV3MemberName& setName,
                                                uint32_t nLevels, bool bOptional, EventCriteriaSet_t* pSet, CUtlString* pError) {
    KeyValues3* pCriteria = pKV->FindMemberVal(criteriaName);
    KeyValues3* pCriteriaSet = pKV->FindMemberVal(setName);
    if (!pCriteria && !pCriteriaSet) {
        if (bOptional) {
            return true;
        }
        AppendErrorLine(pError, CFmtStr1024("Unable to find either a criteria or a criteria set on this object!"));
        return false;
    }
    if (pCriteria && pCriteriaSet) {
        AppendErrorLine(pError, CFmtStr1024("Found both a criteria and a criteria set! Only one of these may be set!"));
        return false;
    }
    if (pCriteria) {
        if (!ParseCriteria(pCriteria, nLevels, pSet, pError)) {
            AppendErrorLine(pError, CFmtStr1024("Failed to parse criteria block!"));
            return false;
        }
        pSet->m_vecMustComplete.AddToTail(pSet->m_vecCriteria.Count());
        return true;
    }
    if (!ParseCriteriaSet(pCriteriaSet, nLevels, pSet, pError)) {
        AppendErrorLine(pError, CFmtStr1024("Failed to parse criteria set!"));
        return false;
    }
    return true;
}

template <class T>
static T FindInDictionary(const CUtlDict<T>& dictionary, const char* pszName) {
    int iElement = dictionary.Find(pszName);
    return iElement != dictionary.InvalidIndex() ? dictionary.m_Elements[iElement] : nullptr;
}

bool CDACEventDefinition::ParseChallengeSpecifier(KeyValues3* pKV, EventChallengeSpecifier_t* pSpecifier, CUtlString* pError) {
    const char* pszList = pKV->GetMemberStringRaw(CKV3MemberName(0x5fb60e57, "challenge_list"), "");
    if (pszList && pszList[0]) {
        pSpecifier->m_pList = FindInDictionary(m_dictChallengeLists, pszList);
        if (!pSpecifier->m_pList) {
            AppendErrorLine(pError, CFmtStr1024("Challenge specifier references another challenge list %s that cannot be found!", pszList));
            return false;
        }
    }

    const char* pszChallenge = pKV->GetMemberStringRaw(CKV3MemberName(0xcadfdf48, "challenge"), "");
    uint8_t nConfig = pKV->GetMemberInt(CKV3MemberName(0xdf99bf68, "config"), 0);
    if (pszChallenge && pszChallenge[0]) {
        const EventChallengeDef_t* pChallenge = FindInDictionary(m_dictChallenges, pszChallenge);
        if (!pChallenge) {
            AppendErrorLine(pError, CFmtStr1024("Challenge specifier references challenge %s, but no challenge with this name could be found!", pszChallenge));
            return false;
        }
        if (pChallenge->m_bDisabled) {
            AppendErrorLine(pError, CFmtStr1024("Challenge specifier references challenge %s, this challenge has been disabled!", pszChallenge));
            return false;
        }
        if (nConfig == 0) {
            pSpecifier->m_pChallenge = pChallenge;
            if (pChallenge->m_vecConfigs.Count() == 0) {
                AppendErrorLine(pError, CFmtStr1024("Challenge specifier references challenge %s, but does not specify a config and this challenge cannot be rolled!",
                                                    pszChallenge));
                return false;
            }
        } else {
            pSpecifier->m_pConfig = FindChallengeConfig(pChallenge->m_nChallengeID, nConfig);
            if (!pSpecifier->m_pConfig) {
                AppendErrorLine(pError, CFmtStr1024("Challenge specifier references challenge %s with config %u but no configuration with that ID can be found!",
                                                    pszChallenge, nConfig));
                return false;
            }
            if (pSpecifier->m_pConfig->m_bDisabled) {
                AppendErrorLine(pError, CFmtStr1024("Challenge specifier references challenge %s with config %u this configuration has been disabled!",
                                                    pszChallenge, nConfig));
                return false;
            }
        }
    }

    uint32_t nReferences = 0;
    if (pSpecifier->m_pList) {
        nReferences++;
    }
    if (pSpecifier->m_pChallenge) {
        nReferences++;
    }
    if (pSpecifier->m_pConfig) {
        nReferences++;
    }
    if (nReferences == 0) {
        AppendErrorLine(pError, CFmtStr1024("Challenge specifier contains an entry that doesn't reference another list or a challenge!"));
        return false;
    }
    if (nReferences > 1) {
        AppendErrorLine(pError, CFmtStr1024("Challenge specifier contains an entry that references both a challenge list and a challenge!"));
        return false;
    }
    return true;
}

bool CDACEventDefinition::ParseChallengeSlots(KeyValues3* pKV, CUtlString* pError) {
    KeyValues3* pSlot;
    for (KeyValues3::ArrayIter it = pKV->GetArrayIter(); it.GetCurrent(pSlot); it.Advance()) {
        const char* pszName = pSlot->GetMemberStringRaw(CKV3MemberName(0x70e8f456, "name"), "");
        EventChallengeSlotID_t nSlotID = pSlot->GetMemberInt(CKV3MemberName(0x18be5e5f, "id"), 0);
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

// The second pass over "claims": the names and ids are known, the rewards may refer to any of them.
bool CDACEventDefinition::ParseClaimRewards(KeyValues3* pKV, CUtlString* pError) {
    KeyValues3* pClaimKV;
    for (KeyValues3::ArrayIter it = pKV->GetArrayIter(); it.GetCurrent(pClaimKV); it.Advance()) {
        EventClaimID_t nClaimID = pClaimKV->GetMemberInt(CKV3MemberName(0x18be5e5f, "id"), 0);
        int iClaim = m_mapClaims.FindKey(nClaimID);
        EventClaim_t* pClaim = iClaim != m_mapClaims.InvalidIndex() ? &m_mapClaims[iClaim] : nullptr;
        if (!pClaim) {
            AppendErrorLine(pError, CFmtStr1024("Internal error. Unable to find claim %u on second iteration for loading criteria", nClaimID.m_nValue));
            return false;
        }

        KeyValues3* pRewards = pClaimKV->FindMemberStatic(0x77cf2382, "rewards");
        if (!pRewards) {
            AppendErrorLine(pError, CFmtStr1024("Claim %s(%u) does not have a rewards block", pClaim->m_sName.Get(), pClaim->m_nClaimID.m_nValue));
            return false;
        }
        {
            CUtlString sRewardsError;
            if (!ParseRewards(pRewards, &pClaim->m_rewards, nullptr, &sRewardsError)) {
                AppendErrorLine(pError, CFmtStr1024("Claim %s(%u) failed to load rewards: %s", pClaim->m_sName.Get(), pClaim->m_nClaimID.m_nValue,
                                                    sRewardsError.Get()));
                return false;
            }
        }
        if (!ParseCriteriaOrSet(pClaimKV, CKV3MemberName(0x26a30588, "criteria"), CKV3MemberName(0xc3b6a850, "criteria_set"),
                                pClaim->m_unMaxClaims, false, &pClaim->m_criteria, pError)) {
            AppendErrorLine(pError, CFmtStr1024("Claim %s(%u) failed to load criterias", pClaim->m_sName.Get(), pClaim->m_nClaimID.m_nValue));
            return false;
        }
    }
    return true;
}
