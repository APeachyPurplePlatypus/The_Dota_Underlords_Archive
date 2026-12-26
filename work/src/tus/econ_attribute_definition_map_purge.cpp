// Purge of the attribute map of CEconItemSchema (+0x198), server.dll:0x2979b0, client.dll:0x6b0fa0 (190 B).
// src: ~CEconItemSchema (server.dll:0x298878) and the attribute parser pass this member; each element gets the vtable of
//      CEconItemAttributeDefinition (server.dll:0xf98350) before its node is freed.
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src
#include "source2/econ_item_attribute.h"
#include "source2/econ_schema_map_elements.h"
#include "source2/tier1/utlmap.h"

typedef CUtlMap<int, CEconItemAttributeDefinition, int, CDefLess<int> > AttributeMap_t;
template void CUtlRBTree<AttributeMap_t::Node_t, int, AttributeMap_t::CKeyLess>::Purge();
