// src: str server.dll:0xeed040 names the tree of the map: CUtlMap<const CSchemaClassInfo*,
//      CUtlVector<CEventDispatcher_Base::EventListenerInfo_t>, unsigned int, bool (*)(...)>. The function here is the copy
//      constructor of its node, server.dll:0x773f20 and client.dll:0x128e70. The compiler makes it for the tree's NewNode
//      (server.dll:0x777870, client.dll:0x129430, 583 B each), which is a real neighbour that does not match: 707 B here. The
//      cause is not verified. It has no row.
#include "source2/tier1/eventdispatcher.h"
#include "source2/tier1/utlmap.h"

typedef CUtlMap<const CSchemaClassInfo*, CUtlVector<CEventDispatcher_Base::EventListenerInfo_t>, unsigned int> EventListenerMap_t;

template unsigned int EventListenerMap_t::CTree::NewNode(const EventListenerMap_t::Node_t*);
