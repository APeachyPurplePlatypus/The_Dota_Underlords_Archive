// src: str ("CUtlRBTree<struct CBlockedConnectionsPartial::BlockPartial_t,unsigned int,bool (__cdecl*)(struct ..." at server.dll:0xfa9fa0,
//      referenced by NewNode at server.dll:0xa4dea0);
//      public Source 2 SDK tier1/utlrbtree.h CUtlRBTree<T, I, L, M>::InsertIfNotFound.
// Reconstructed Source 2 server CUtlRBTree<CBlockedConnectionsPartial::BlockPartial_t, unsigned int>::InsertIfNotFound (server.dll:0xa432a0, 270 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stdint.h>
#include "../../include/source2/tier1/utlrbtree.h"

// src: str (server.dll:0xfa9fa0); 24-byte node payload (Node_t stride 0x28 - Links_t 0x10 = 0x18).
class CBlockedConnectionsPartial {
public:
    struct BlockPartial_t {
        uint64_t m_nAreaA;     // src: guess - nav connection endpoint A
        uint64_t m_nAreaB;     // src: guess - nav connection endpoint B
        uint64_t m_nBlockMask; // src: guess - blocked connection mask
    };
};
static_assert(sizeof(CBlockedConnectionsPartial::BlockPartial_t) == 0x18, "BlockPartial_t size");
static_assert(sizeof(UtlRBTreeNode_t<CBlockedConnectionsPartial::BlockPartial_t, unsigned int>) == 0x28, "RBTree Node_t size");

// server.dll:0xa432a0 (270 B)
template unsigned int CUtlRBTree<CBlockedConnectionsPartial::BlockPartial_t, unsigned int>::InsertIfNotFound(
    const CBlockedConnectionsPartial::BlockPartial_t& insert);
