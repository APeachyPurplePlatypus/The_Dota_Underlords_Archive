// The database of response rules: what it forgets on a reload and how it starts over.
// src: public Source SDK 2013 responserules/runtime/response_system.cpp, tier1/utldict.h
//      server.dll:0xbd7a60 ResetResponseGroups (425 B; the public body has no loop over the rules);
//      server.dll:0xbd7780, client.dll:0xbf4f60 the dictionary of enumerations, RemoveAll (506 B);
//      server.dll:0xbd7980, client.dll:0xbf5160 the tree of the criteria dictionary, RemoveAll (213 B).
// Clear (server.dll:0xbd7250, client.dll:0xbf4bf0) and the dictionary function it calls first (0xbd7590, 0xbf4d70) are here without
// a row: the shipped code calls two tree functions that this source expands (work/notes/PARKED.md).
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/response_system.h"

// src: public Source SDK tier1/utldict.h
template <class T, class I>
void CUtlDict<T, I>::RemoveAll() {
    I index = m_Elements.FirstInorder();
    while (index != m_Elements.InvalidIndex()) {
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(index)));
        index = m_Elements.NextInorder(index);
    }
    m_Elements.RemoveAll();
}

void CResponseSystem::Clear() {
    m_Responses.PurgeAndDeleteElements();
    m_Criteria.RemoveAll();
    m_RulePartitions.RemoveAll();
    m_Enumerations.RemoveAll();
}

void CResponseSystem::ResetResponseGroups() {
    unsigned int c = m_Responses.Count();
    for (unsigned short i = 0; i < c; i++) {
        m_Responses[i]->Reset();
    }
    for (ResponseRulePartition::tIndex idx = m_RulePartitions.First(); m_RulePartitions.IsValid(idx); idx = m_RulePartitions.Next(idx)) {
        Rule& rule = m_RulePartitions[idx];
        if (!rule.IsEnabled() || rule.m_bEnableOnReset)
            rule.Enable();
    }
}
