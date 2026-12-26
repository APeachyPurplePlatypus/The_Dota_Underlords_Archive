#pragma once
// The table of asset modifier types: type name -> function that creates a modifier of that type.
// src: strings "activity" ... "terrain_particle_effect" with their factories in the 55 initializers from server.dll:0x883f0 and
//      client.dll:0x5db70; the map is server.dll:0x11faa70, client.dll:0x10c96e0 (constructed with "case sensitive" by
//      server.dll:0x88390, client.dll:0x5db10); str "type" (the key read before the lookup).
// All names here are guesses.
#include "tier0_memalloc.h"
#include "server_asset_modifier.h"
#include "tier1/keyvalues.h"
#include "tier1/utlstringmap.h"

typedef CAssetModifier* (*AssetModifierFactoryFn)(KeyValues* pKV, KeyValues* pDefinition, bool bParseCriteria, int nMinPriority);

extern CUtlStringMap<AssetModifierFactoryFn> g_mapAssetModifierFactories;

template <typename T>
CAssetModifier* CreateAssetModifier(KeyValues* pKV, KeyValues* pDefinition, bool bParseCriteria, int nMinPriority) {
    T* pModifier = new T(pKV, pDefinition, bParseCriteria, nMinPriority);
    if (pModifier)
        pModifier->Parse(pDefinition);
    return pModifier;
}

// Expanded in server.dll:0x9999d0, 0x9b6bd8, 0x9bce36, 0x9c83f8. Not proven byte for byte: none of them is recorded yet.
inline CAssetModifier* CreateAssetModifierOfType(KeyValues* pKV, KeyValues* pDefinition, bool bParseCriteria, int nMinPriority) {
    if (!pKV)
        return nullptr;
    UtlSymId_t index = g_mapAssetModifierFactories.Find(pKV->GetString("type", nullptr));
    if (index == g_mapAssetModifierFactories.InvalidIndex())
        return nullptr;
    return g_mapAssetModifierFactories[index](pKV, pDefinition, bParseCriteria, nMinPriority);
}
