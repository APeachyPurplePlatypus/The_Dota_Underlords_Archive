// src: guess - KV3 loader first pass for event claims (server.dll:0x19bf80, 1403 B;
//      str "Found multiple claims using the same name of %s", "max_claims"),
//      plus EventClaimRewards_t::operator= (server.dll:0x19eb50 / client.dll:0x1ca5e0, 574 B)
//      and CUtlVector<EventNoDupeList_t*>::operator= (server.dll:0x1f12c0 / client.dll:0x1ca1f0, 295 B).

#include "source2/dac_event_challenges.h"
#include "source2/dac_item_event_definition.h"
#include "source2/tier1/fmtstr.h"

EventClaimRewards_t& EventClaimRewards_t::operator=(const EventClaimRewards_t& other) = default;

static void AppendErrorLine(CUtlString* pError, const char* pszMessage) {
    pError->Append(pszMessage);
    pError->Append('\n');
}

static bool IsEmptyString(const char* psz) {
    return !psz || !psz[0];
}

inline EventClaim_t* CDACEventDefinition::FindClaim(EventClaimID_t nClaimID) {
    int iClaim = m_mapClaims.FindKey(nClaimID);
    return iClaim != m_mapClaims.InvalidIndex() ? &m_mapClaims[iClaim] : nullptr;
}

inline EventClaim_t* CDACEventDefinition::FindClaimByName(const char* pszName) {
    FOR_EACH_MAP_FAST(m_mapClaims, i) {
        EventClaim_t* pClaim = &m_mapClaims[i];
        if (pClaim->m_sName.IsEqual_CaseInsensitive(pszName)) {
            return pClaim;
        }
    }
    return nullptr;
}

bool CDACEventDefinition::ParseClaims(KeyValues3* pKV, CUtlString* pError) {
    for (KeyValues3::ArrayIter it = pKV->GetArrayIter(); ; it.Advance()) {
        KeyValues3* pClaimKV;
        if (!it.GetCurrent(pClaimKV)) {
            break;
        }
        const char* pszName = pClaimKV->GetMemberStringRaw(CKV3MemberName(0x70e8f456u, "name"), "");
        EventClaimID_t nClaimID = pClaimKV->GetMemberInt(CKV3MemberName(0x18be5e5fu, "id"), 0);
        if (IsEmptyString(pszName)) {
            AppendErrorLine(pError, CFmtStr1024("Found a claim with an empty name, likely missing the 'name' field"));
            return false;
        }
        if (0 == nClaimID.m_nValue) {
            AppendErrorLine(pError, CFmtStr1024("Found a claim with an invalid ID, likely missing the 'id' field. 0 is not a valid ID"));
            return false;
        }
        if (FindClaim(nClaimID) != nullptr) {
            AppendErrorLine(pError, CFmtStr1024("Found multiple claims using the same ID of %u", nClaimID.m_nValue));
            return false;
        }
        if (FindClaimByName(pszName) != nullptr) {
            AppendErrorLine(pError, CFmtStr1024("Found multiple claims using the same name of %s", pszName));
            return false;
        }

        EventClaim_t claim;
        claim.m_nClaimID = nClaimID;
        claim.m_sName = pszName;
        claim.m_bClientAutoClaim = pClaimKV->GetMemberBool(CKV3MemberName(0x691b7991u, "client_auto_claim"), false);
        claim.m_bDisabled = pClaimKV->GetMemberBool(CKV3MemberName(0x6c39af4au, "disabled"), false);
        claim.m_vecTags.RemoveAll();
        ParseKV3Tags(&claim.m_vecTags, pClaimKV->FindMemberStatic(0xed50f3a9u, "tags"));
        claim.m_unMaxClaims = pClaimKV->GetMemberInt(CKV3MemberName(0x5360c9bbu, "max_claims"), 1);
        if (claim.m_unMaxClaims < 1 || claim.m_unMaxClaims > 100) {
            AppendErrorLine(pError, CFmtStr1024("Claim %s(%u) has an invalid number of max claims: %u",
                                                claim.m_sName.Get(), claim.m_nClaimID.m_nValue, claim.m_unMaxClaims));
            return false;
        }

        m_mapClaims.Insert(claim.m_nClaimID, claim);
    }
    return true;
}
