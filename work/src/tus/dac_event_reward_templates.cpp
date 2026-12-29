// src: disasm and strings; server.dll:0x1979a0 / client.dll:0x68c010 (CDACEventDefinition::ParseRewardTemplates, 741 B).
#include "source2/tier0_memalloc.h"
#include "source2/dac_event_challenges.h"
#include "source2/dac_item_event_definition.h"
#include "source2/tier1/fmtstr.h"

static void AppendErrorLine(CUtlString* pError, const char* pszMessage) {
    pError->Append(pszMessage);
    pError->Append('\n');
}

bool CDACEventDefinition::ParseRewardTemplates(KeyValues3* pKV, CUtlString* pError) {
    KeyValues3* pTemplateKV;
    for (KeyValues3::ArrayIter it = pKV->GetArrayIter(); it.GetCurrent(pTemplateKV); it.Advance()) {
        const char* pszName = pTemplateKV->GetMemberStringRaw(CKV3MemberName(0x70e8f456, "name"), "");
        CUtlDict<EventClaimRewards_t*>& dict = m_dictRewardTemplates;
        int iExisting = dict.Find(pszName);
        if (!pszName || dict.IsValidIndex(iExisting) || !pszName[0]) {
            AppendErrorLine(pError, CFmtStr1024("Encountered a multiple reward templates with the name %s", pszName));
            return false;
        }
        EventClaimRewards_t* pRewards = new EventClaimRewards_t;
        if (!ParseRewards(pTemplateKV, pRewards, nullptr, pError)) {
            AppendErrorLine(pError, CFmtStr1024("Failed to parse reward template %s", pszName));
            return false;
        }
        dict.InsertWithDupes(pszName, pRewards);
    }
    return true;
}
