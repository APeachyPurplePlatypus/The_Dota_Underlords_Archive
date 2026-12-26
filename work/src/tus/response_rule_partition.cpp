// The 256 buckets that hold the response rules.
// src: public Source SDK 2013 responserules/runtime/response_types_internal.cpp
//      server.dll:0xbd9640, client.dll:0xbf53f0 RemoveAll (512 B); server.dll:0xbd9570, client.dll:0xbf5320 GetElementName (208 B);
//      server.dll:0xbd9510 Count (94 B), called where "Importing a response system with no Rules" is printed (server.dll:0xbd84e6).
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/response_types_internal.h"

void ResponseRulePartition::RemoveAll() {
    for (int bukkit = 0; bukkit < N_RESPONSE_PARTITIONS; ++bukkit) {
        for (unsigned short i = m_RuleParts[bukkit].FirstInorder(); i != m_RuleParts[bukkit].InvalidIndex(); i = m_RuleParts[bukkit].NextInorder(i)) {
            delete m_RuleParts[bukkit][i];
        }
        m_RuleParts[bukkit].RemoveAll();
    }
}

int ResponseRulePartition::Count() {
    int count = 0;
    for (int bukkit = 0; bukkit < N_RESPONSE_PARTITIONS; ++bukkit) {
        count += m_RuleParts[bukkit].Count();
    }
    return count;
}

const char* ResponseRulePartition::GetElementName(const tIndex& i) const {
    return m_RuleParts[BucketFromIdx(i)].GetElementName(PartFromIdx(i));
}
