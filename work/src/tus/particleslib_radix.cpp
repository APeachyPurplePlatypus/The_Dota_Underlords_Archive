// src: client.dll:0xbc1520 (CPickledRadixTrie::MakeIterator, 68 B, exact-refs)
// Reconstructed Source 2 client CPickledRadixTrie iterator construction TU.
// Canonical recipe: area=panorama/game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/particleslib_radix.h"

PickledRadixIterator_t CPickledRadixTrie::MakeIterator(const PickledRadixNode_t* pNode) const {
    PickledRadixIterator_t it;
    it.m_pTrie = this;
    it.m_nNodeIndex = static_cast<int32_t>(pNode - GetNodeBase());
    return it;
}
