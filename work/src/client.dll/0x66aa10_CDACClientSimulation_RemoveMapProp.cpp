// src: client.dll:0x66a8c0 (326 B, 4ch) and 0x66aa10 (352 B, 3ch); called by C_DACMapProp::OnPropSpawn
//      (0x61cb40) and C_DACMapProp::UpdateOnRemove (0x61cee0) on g_DACClientSimulation (0x1159bd0) to add/remove
//      the prop handle in m_vecUnkcd0 (+0xcd0).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include "source2/client_entities.h"
#include "source2/dac_client_simulation.h"
#include "source2/server_entity_handle_list.h"
#include "source2/entity_handle_parts.h"

class C_DACMapProp : public C_BaseEntity {};

class CDACClientSimulation_MapProps : public CDACClientSimulation {
public:
    uint8_t AddMapProp(C_DACMapProp* pProp); // client.dll:0x66a8c0 (326 B, 4ch)
    void RemoveMapProp(C_DACMapProp* pProp); // client.dll:0x66aa10 (352 B, 3ch)
};

uint8_t CDACClientSimulation_MapProps::AddMapProp(C_DACMapProp* pProp) {
    CHandle<C_DACMapProp> hProp;
    SetHandlePartsFromEntity(hProp, pProp);
    return static_cast<uint8_t>(reinterpret_cast<CUtlVector<CHandle<C_DACMapProp>>&>(m_vecUnkcd0).AddToTail(hProp));
}

void CDACClientSimulation_MapProps::RemoveMapProp(C_DACMapProp* pProp) {
    CHandle<C_DACMapProp> hProp;
    SetHandlePartsFromEntity(hProp, pProp);
    reinterpret_cast<CUtlVector<CHandle<C_DACMapProp>>&>(m_vecUnkcd0).FindAndRemove(hProp);
}
