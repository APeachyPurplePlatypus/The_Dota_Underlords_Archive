// The model modifier that an item definition has for an asset.
// src: client.dll:0x1ff520; see econ_asset_modifier_lookup.cpp for the family and for the reason of the link-time group.
// A source of its own: beside GetFirstAssetModifier<CModelModifier> our compiler keeps the lookup that both use as a call. That is an
// observation about our compile unit, not a statement about the original file.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_def.h"

int CModelModifier::s_nType;
IMPLEMENT_ASSET_MODIFIER_TYPE(CModelModifier)

template const CModelModifier* FindAssetModifier<CModelModifier>(const CEconItemDefinition*, const char*); // client.dll:0x1ff520 (387 B)
