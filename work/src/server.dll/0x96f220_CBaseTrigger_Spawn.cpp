// src: RTTI .?AVCBaseTrigger@@ slot 7; public Source SDK game/server/triggers.cpp CBaseTrigger::Spawn (spawn flags).
#define GAME_DLL
#include "source2/server_trigger.h"
#include "source2/server_collision_attribute_change.h"
#include "include/entity_flag_setters.h"

// src: public Source SDK triggers.h
enum {
    SF_TRIGGER_ALLOW_CLIENTS = 0x1,
    SF_TRIGGER_ALLOW_NPCS = 0x2,
    SF_TRIGGER_ONLY_PLAYER_ALLY_NPCS = 0x10,
    SF_TRIGGER_ONLY_CLIENTS_IN_VEHICLES = 0x20,
    SF_TRIGGER_ONLY_CLIENTS_OUT_OF_VEHICLES = 0x200,
    SF_TRIGGER_ONLY_NPCS_IN_VEHICLES = 0x800,
};

enum { INTERACTION_LAYER_IGNORED_BY_TRIGGERS = 1 << 30 }; // guess: name

// server.dll:0x96f220 (384 B)
void CBaseTrigger::Spawn(const CEntityKeyValues* pKeyValues) {
    CollisionProp_AddInteractsExclude(&m_Collision, INTERACTION_LAYER_IGNORED_BY_TRIGGERS);
    CBaseEntity::Spawn(pKeyValues);

    if (HasSpawnFlags(this, SF_TRIGGER_ONLY_PLAYER_ALLY_NPCS) || HasSpawnFlags(this, SF_TRIGGER_ONLY_NPCS_IN_VEHICLES))
        AddSpawnFlags(this, SF_TRIGGER_ALLOW_NPCS);
    if (HasSpawnFlags(this, SF_TRIGGER_ONLY_CLIENTS_IN_VEHICLES))
        AddSpawnFlags(this, SF_TRIGGER_ALLOW_CLIENTS);
    if (HasSpawnFlags(this, SF_TRIGGER_ONLY_CLIENTS_OUT_OF_VEHICLES))
        AddSpawnFlags(this, SF_TRIGGER_ALLOW_CLIENTS);
}
