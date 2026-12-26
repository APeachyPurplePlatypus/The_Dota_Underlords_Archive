// The temporary entity that puts a decal on an entity.
// src: client.dll:0x8c1640 (C_TempEntsSystem slot 12, Decal; RTTI .?AVC_TempEntsSystem@@) is the only caller; public Source SDK
//      game/client/c_te_decal.cpp (TE_Decal), without its tool recording and its message for a missing entity.
#include "source2/client_gamemovement.h"
#include "source2/client_entity_index_lookup.h"
#include "source2/tempents_system.h"

// client.dll:0x8c90d0 (255 B)
void TE_Decal(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* start, int entity, int hitbox, int index) {
    CGameTrace tr;
    C_BaseEntity* ent = ClientEntityByIndex(CEntityIndex(entity));
    if (ent) {
        ent->AddDecal(*start, *pos, *pos, hitbox, index, false, tr, -1, nullptr);
    }
}
