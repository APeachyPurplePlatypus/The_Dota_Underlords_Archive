// src: str "hasFriendly_%s" (client.dll:0xe48270); guess - visitor appending friendly board unit criteria to CResponseCriteriaSet
// client.dll:0x6d7560 (112 B)

#include "source2/client_dac_npc.h"
#include "source2/dac_definitions.h"
#include "source2/response_criteria_set.h"
#include "source2/tier1/fmtstr.h"

class CFriendlyUnitCriteriaVisitor {
public:
    virtual void Visit(const void* pKey, C_DAC_NPC* const* ppUnit);
    CResponseCriteriaSet* m_pCriteria; // +0x08
};

void CFriendlyUnitCriteriaVisitor::Visit(const void* pKey, C_DAC_NPC* const* ppUnit) {
    (void)pKey;
    C_DAC_NPC* pNPC = *ppUnit;
    if (!pNPC->m_bIsOnBench && pNPC->m_iTeamNum == 2) {
        m_pCriteria->AppendCriteria(CFmtStr("hasFriendly_%s", pNPC->m_pUnitDef->m_strName.Get()), "1", 1.0f);
    }
}
