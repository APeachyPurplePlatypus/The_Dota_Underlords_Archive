// src: guess - CUtlRadixTrie slot 5 returns the owner and node index (client.dll:0xbb99e0).
#include "source2/particleslib_radix.h"

UtlRadixIterator_t CUtlRadixTrie::MakeIterator(const UtlRadixNode_t* pNode) const {
    UtlRadixIterator_t it;
    it.m_pTrie = this;
    it.m_nNodeIndex = static_cast<int32_t>(pNode - GetNodeBase());
    return it;
}
