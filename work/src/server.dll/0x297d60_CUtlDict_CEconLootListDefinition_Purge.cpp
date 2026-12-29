// src: public Source SDK tier1/utldict.h; CEconItemSchema::m_mapLootLists (+0x2b8)
//      server.dll:0x297d60, client.dll:0x6ad950 (295 B x2, CUtlDict<CEconLootListDefinition, int>::Purge).
//      server.dll:0x297c80, client.dll:0x6b1270 (212 B x2, CUtlRBTree<...CEconLootListDefinition...>::Purge).
#include "source2/econ_loot_list_definition.h"
#include "source2/tier1/utldict.h"

template <class T, class I>
void CUtlDict<T, I>::Purge() {
    I index = m_Elements.FirstInorder();
    while (index != m_Elements.InvalidIndex()) {
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(index)));
        index = m_Elements.NextInorder(index);
    }
    m_Elements.Purge();
}

template CUtlDict<CEconLootListDefinition, int>::~CUtlDict();
template void CUtlDict<CEconLootListDefinition, int>::Purge();
