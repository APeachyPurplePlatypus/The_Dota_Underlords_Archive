// src: RTTI CImpactEffectsList vtable slot 0 (client.dll:0x851250).
// src: guess - SetCount discards the previous surface properties before resizing.
#include "source2/impact_effects_list.h"

template <class T>
void CSurfacePropReloadableDataTable<T>::SetCount(int nCount)
{
    m_Data.RemoveAll();
    m_Data.SetCountNonDestructively(nCount);
}

template void CSurfacePropReloadableDataTable<CImpactEffectElement>::SetCount(int);
