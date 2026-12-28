// CUtlDict<int, int>::Purge, client.dll:0x6b0ca0 (439 B), the dictionary CChoreoScene::m_TimeZoomLookup.
// src: public Source SDK choreoscene.cpp; the destructor of CChoreoScene (client.dll:0xa3a0f0) calls it at 0xa3a118. The linker
//      folded other element types of the same size into the function.
// The destructor below is a real neighbour that does not match yet: our build expands the destructor of the dictionary's tree
// (shipped: a call of 0x123b40). It has no row
// Recipe: tier1 container, 14.29.30148 valve /Ob3 /fp:fast.
#include "../../include/source2/choreo_scene.h"

// src: public Source SDK tier1/utldict.h
template <class T, class I>
void CUtlDict<T, I>::Purge()
{
    I index = m_Elements.FirstInorder();
    while (index != m_Elements.InvalidIndex())
    {
        g_pMemAlloc->Free((void*)m_Elements.Key(index));
        index = m_Elements.NextInorder(index);
    }
    m_Elements.Purge();
}

// client.dll:0xa3a0f0, server.dll:0xb05ac0 (760 B each): does not match yet
CChoreoScene::~CChoreoScene()
{
    DeleteSceneObjects();
}
