// src: RTTI (.?AVC_EntityFlame@@ in client.dll:0x7f3df0, 0x7f4270, 0x7f4390)
// Reconstructed C_EntityFlame methods: UpdateOnRemove, OnClientSpawned, RemoveFlameEntity.

#include "../../include/source2/client_entity_flame.h"

void C_EntityFlame::UpdateOnRemove() {
    DestroyFlameEffect();
    EntityFlame_BaseEntityUpdateOnRemove(this);
}

void C_EntityFlame::OnClientSpawned() {
    EntityFlame_BaseEntityOnSpawned(this);
    AddToEntityList(1, 0);
    CreateFlameEffect();
}

void C_EntityFlame::RemoveFlameEntity() {
    DestroyFlameEffect();
    UTIL_Remove(this);
}
