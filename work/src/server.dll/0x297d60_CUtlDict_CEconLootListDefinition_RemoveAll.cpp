// src: public tier1 utldict.h - CUtlDict<CEconLootListDefinition, int>::RemoveAll
//      (CEconItemSchema::m_mapLootLists; server.dll:0x297d60, client.dll:0x6ad950, 295 B x 2 = 590 B)
#include "source2/econ_loot_list_definition.h"
#include "source2/tier1/utldict.h"

typedef CUtlMap<const char*, CEconLootListDefinition, int>::CTree LootListTree_t;

extern template void LootListTree_t::Purge();

template <>
int LootListTree_t::NextInorder(int i) const
{
    if (!IsValidIndex(i))
        return InvalidIndex();

    int next;
    if (RightChild(i) != InvalidIndex()) {
        next = RightChild(i);
        int left;
        while ((left = LeftChild(next)) != InvalidIndex())
            next = left;
    } else {
        next = Parent(i);
        while (IsRightChild(i)) {
            i = next;
            if (i == InvalidIndex())
                break;
            next = Parent(i);
        }
    }
    return next;
}

template <class T, class I>
void CUtlDict<T, I>::RemoveAll()
{
    for (I i = m_Elements.FirstInorder(); i != m_Elements.InvalidIndex(); i = m_Elements.NextInorder(i))
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(i)));
    m_Elements.Purge();
}

template void CUtlDict<CEconLootListDefinition, int>::RemoveAll();
