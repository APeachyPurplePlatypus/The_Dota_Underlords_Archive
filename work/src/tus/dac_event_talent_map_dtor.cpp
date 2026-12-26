// CDACEventDefinition::m_mapUnderlordTalents (source2/dac_item_event_definition.h, +0x2d0): the destructor of the map
// src: ~CDACEventDefinition passes the member (server.dll:0x19474e, client.dll:0x6894c5); its loader server.dll:0x199300 appends the
//      talents of one level to the vectors.
#include "source2/dac_event_ids.h"
#include "source2/econ_item_tools.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlvector.h"

// server.dll:0x1f0280, client.dll:0x6a9840 (429 B)
template CUtlHashMapLarge<uint32_t, CUtlVector<item_definition_index_t> >::~CUtlHashMapLarge();
