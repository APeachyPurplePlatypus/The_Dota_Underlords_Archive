// src: public SDK tier1/utldict.h (RemoveAll: free every key, then empty the tree). The element type is that of the item levels of the
//      economy schema, whose parser server.dll:0x9b8030 calls it first (at 0x9b8061). server.dll:0x71cd40, client.dll:0x60c3f0
#define SOURCE2_NO_GLOBAL_DELETE

#include "source2/tier1/utldict.h"
#include "source2/tier1/utlvector.h"

class CItemLevelingDefinition;

template <class T, class I>
void CUtlDict<T, I>::RemoveAll()
{
    for (I index = m_Elements.FirstInorder(); index != m_Elements.InvalidIndex(); index = m_Elements.NextInorder(index)) {
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(index)));
    }
    m_Elements.RemoveAll();
}

template void CUtlDict<CUtlVector<CItemLevelingDefinition>*, int>::RemoveAll();
