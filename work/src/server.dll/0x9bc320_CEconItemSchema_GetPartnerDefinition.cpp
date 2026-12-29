// src: RTTI .?AVCEconItemSchema@@ (m_mapTeams +0x1f8, m_mapCorporations +0x228);
//      called by CItemSocket_Spectator::GetImagePath (server.dll:0x9bed00, client.dll:0x9172b0);
//      server.dll:0x9bc320 (249 B), client.dll:0x914a00 (249 B).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/econ_item_schema.h"
#include "source2/econ_schema_map_elements.h"

static inline const CEconItemSchema::DefinitionMap<uint32_t, ItemPartner_t>* GetPartnerMap(
    const CEconItemSchema* pSchema, int ePartnerType) {
    switch (ePartnerType) {
    case 0:
        return &pSchema->m_mapCorporations;
    case 1:
        return &pSchema->m_mapTeams;
    default:
        return nullptr;
    }
}

static inline const ItemPartner_t* FindPartnerEntry(
    const CEconItemSchema* pSchema, int ePartnerType, uint32_t unID) {
    const CEconItemSchema::DefinitionMap<uint32_t, ItemPartner_t>* pMap = GetPartnerMap(pSchema, ePartnerType);
    if (!pMap) {
        return nullptr;
    }
    int idx = pMap->Find(unID);
    const CEconItemSchema::DefinitionMap<uint32_t, ItemPartner_t>* pMap2 = GetPartnerMap(pSchema, ePartnerType);
    if (!pMap2) {
        return nullptr;
    }
    if (!pMap2->IsValidIndex(idx)) {
        return nullptr;
    }
    return &pMap2->Element(idx);
}

// src: guess - partner lookup by type (0 = corporation, 1 = team) and ID (server.dll:0x9bc320, client.dll:0x914a00)
const ItemPartner_t* CEconItemSchema::GetPartnerDefinition(int ePartnerType, uint32_t unID) const {
    return FindPartnerEntry(this, ePartnerType, unID);
}
