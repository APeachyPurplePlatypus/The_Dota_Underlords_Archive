// src: str "CTSQueue<class GCSDK::CWorkItem *,0>::CTSQueue" (client.dll:0xaa4e80, 317 B; tslist.h:0x354 / 0x76)
// Area recipe: gcsdk (14.29.30037 valve, no extra flags).
#include "include/tslist_queue.h"

namespace GCSDK {
class CWorkItem; // src: RTTI GCSDK::CWorkItem (name in the __FUNCTION__ string)
}

template CTSQueue<GCSDK::CWorkItem*, 0>::CTSQueue();
