// src: public SDK tier1/utlhashtable.h RemoveAll; entries of 0x24 bytes with a CUtlVector at +0x0c (server.dll:0x431d6c..0x431ddf).
//      Users: the destructors server.dll:0x430d7a and GCStatusTagProxy (0x6f142a). client.dll:0x087280 has the same bytes.
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlvector.h"

// guess: the key is an 8-byte handle of an animation tag and the elements are listener pointers; only the sizes are known
class IAnimTag;
class IAnimTagListener;

typedef CUtlHashtable<uint64_t, CUtlVector<IAnimTagListener*>> AnimTagListenerTable_t;

template void AnimTagListenerTable_t::RemoveAll(); // server.dll:0x431d30 (221 B)
