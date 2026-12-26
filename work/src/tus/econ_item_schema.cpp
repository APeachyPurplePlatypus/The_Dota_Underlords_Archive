// src: RTTI .?AVCEconItemSchema@@ (vtable server.dll 0xda8b80 / client.dll 0xe42940); public SDK 2013
//      game/shared/econ/econ_item_schema.cpp - the quality / rarity lookups of the item schema. The bodies are the
//      SDK's text; what this build does differently is stated per function. Class typing: source2/econ_item_schema.h.
// Recipe: game area, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/econ_item_schema.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp tier0.dll!V_stricmp_fast

// src: public TF2 econ_item_constants.h k_unItemRarity_Any / k_unItemQuality_Any (`mov byte [r15],0xff`)
const uint8_t k_unItemRarity_Any = 0xff;
const uint8_t k_unItemQuality_Any = 0xff;

// server.dll:0x9bba10 / client.dll twin. SDK body (str "any").
bool CEconItemSchema::BGetItemRarityFromName(const char* pchName, uint8_t* nRarity) const
{
    if (0 == V_stricmp_fast("any", pchName)) {
        *nRarity = k_unItemRarity_Any;
        return true;
    }

    FOR_EACH_MAP_FAST(m_mapRarities, i)
    {
        if (0 == V_stricmp_fast(m_mapRarities[i].GetName(), pchName)) {
            *nRarity = m_mapRarities[i].GetDBValue();
            return true;
        }
    }

    return false;
}

// server.dll:0x9bbaf0 / client.dll twin. SDK body.
bool CEconItemSchema::BGetItemQualityFromName(const char* pchName, uint8_t* nQuality) const
{
    if (0 == V_stricmp_fast("any", pchName)) {
        *nQuality = k_unItemQuality_Any;
        return true;
    }

    FOR_EACH_MAP_FAST(m_mapQualities, i)
    {
        if (0 == V_stricmp_fast(m_mapQualities[i].GetName(), pchName)) {
            *nQuality = m_mapQualities[i].GetDBValue();
            return true;
        }
    }

    return false;
}

// SDK body; inline in every user of this file (no out-of-line copy in the modules).
inline const CEconItemQualityDefinition* CEconItemSchema::GetQualityDefinition(int nQuality) const
{
    int iIndex = m_mapQualities.Find(nQuality);
    if (m_mapQualities.IsValidIndex(iIndex))
        return &m_mapQualities[iIndex];
    return nullptr;
}

// SDK body; inline in GetQualityIndex.
inline const CEconItemQualityDefinition* CEconItemSchema::GetQualityDefinitionByName(const char* pszDefName) const
{
    FOR_EACH_MAP_FAST(m_mapQualities, i)
    {
        if (V_stricmp_fast(pszDefName, m_mapQualities[i].GetName()) == 0)
            return &m_mapQualities[i];
    }
    return nullptr;
}

// SDK body; inline in the four rarity getters.
inline const CEconItemRarityDefinition* CEconItemSchema::GetRarityDefinition(int nRarity) const
{
    int iIndex = m_mapRarities.Find(nRarity);
    if (m_mapRarities.IsValidIndex(iIndex))
        return &m_mapRarities[iIndex];
    return nullptr;
}

// SDK body (strcmp, expanded as a byte loop); inline in GetRarityIndex.
inline const CEconItemRarityDefinition* CEconItemSchema::GetRarityDefinitionByName(const char* pszDefName) const
{
    FOR_EACH_MAP_FAST(m_mapRarities, i)
    {
        if (!strcmp(pszDefName, m_mapRarities[i].GetName()))
            return &m_mapRarities[i];
    }
    return nullptr;
}

// server.dll:0x9bbbd0 (vtable slot 15, no unwind data). guess: name; the quality counterpart of GetRarityName.
const char* CEconItemSchema::GetQualityName(uint8_t iQuality)
{
    const CEconItemQualityDefinition* pItemQuality = GetQualityDefinition(iQuality);
    if (!pItemQuality)
        return nullptr;
    else
        return pItemQuality->GetName();
}

// server.dll:0x9bbc60 (vtable slot 16). guess: name; the quality counterpart of GetRarityIndex.
int CEconItemSchema::GetQualityIndex(const char* pszQuality)
{
    const CEconItemQualityDefinition* pQuality = GetQualityDefinitionByName(pszQuality);
    if (pQuality)
        return pQuality->GetDBValue();
    else
        return 0;
}

// server.dll:0x9bbd20 (vtable slot 18, no unwind data). SDK body.
const char* CEconItemSchema::GetRarityName(uint8_t iRarity)
{
    const CEconItemRarityDefinition* pItemRarity = GetRarityDefinition(iRarity);
    if (!pItemRarity)
        return nullptr;
    else
        return pItemRarity->GetName();
}

// server.dll:0x9bbdb0 (vtable slot 19, no unwind data). SDK body.
const char* CEconItemSchema::GetRarityLocKey(uint8_t iRarity)
{
    const CEconItemRarityDefinition* pItemRarity = GetRarityDefinition(iRarity);
    if (!pItemRarity)
        return nullptr;
    else
        return pItemRarity->GetLocKey();
}

// server.dll:0x9bbe40 (vtable slot 20). SDK body, with the hex colour where the SDK returns the colour name
// (str "#ebe2ca").
const char* CEconItemSchema::GetRarityColor(uint8_t iRarity)
{
    const CEconItemRarityDefinition* pItemRarity = GetRarityDefinition(iRarity);
    if (!pItemRarity)
        return nullptr;
    else
        return GetHexColorForAttribColor(pItemRarity->GetAttribColor());
}

// server.dll:0x9bbf50 (vtable slot 21, no unwind data). guess: name ("loot_list" member of the rarity).
const char* CEconItemSchema::GetRarityLootList(uint8_t iRarity)
{
    const CEconItemRarityDefinition* pItemRarity = GetRarityDefinition(iRarity);
    if (!pItemRarity)
        return nullptr;
    else
        return pItemRarity->GetLootList();
}

// server.dll:0x9bbfe0 (vtable slot 22). SDK body.
int CEconItemSchema::GetRarityIndex(const char* pszRarity)
{
    const CEconItemRarityDefinition* pRarity = GetRarityDefinitionByName(pszRarity);
    if (pRarity)
        return pRarity->GetDBValue();
    else
        return 0;
}

// server.dll:0x296ec0 (vtable slot 3, no unwind data). guess: name.
CEconItemDefinition* CEconItemSchema::GetItemDefinitionByMapIndex(int iMapIndex)
{
    if (m_mapItems.IsValidIndex(iMapIndex))
        return m_mapItems[iMapIndex];
    return nullptr;
}
