#pragma once
// Damage from physics collisions and stress. src: public Source SDK game/server/physics_impact_damage.h / .cpp, vphysics_interface.h.
#include "server_entities.h"
#include "server_physics_object.h"

struct impactdamagetable_t;

// src: public Source SDK physics_impact_damage.cpp gDamageTableRegistry
struct damagetable_t {
    const char* pszTableName;
    impactdamagetable_t* pTable;
};
extern damagetable_t gDamageTableRegistry[6];            // src: server.dll:0x11b6730 ("player", "player_vehicle", "npc", "glass", "props", "prevent_impact_damage")
extern impactdamagetable_t gDefaultNPCImpactDamageTable; // src: server.dll:0x11bf8a0 (the table of "npc")

// src: server.dll:0x8b1a90
float CalculatePhysicsImpactDamage(int index, gamevcollisionevent_t* pEvent, const impactdamagetable_t& table, float energyScale,
                                   bool allowStaticDamage, int& damageType, bool bDamageFromHeldObjects = false);

// src: public Source SDK vphysics_interface.h
class IPhysicsCollisionData {
public:
    virtual void GetSurfaceNormal(Vector& out) = 0;
    virtual void GetContactPoint(Vector& out) = 0; // slot 1 (+0x08): 0x842c9f, 0x7c11bc
    virtual void GetContactSpeed(Vector& out) = 0;
};

// src: public Source SDK vphysics_interface.h vphysics_objectstress_t
struct vphysics_objectstress_t {
    vphysics_objectstress_t() : exertedStress(0), receivedStress(0), hasNonStaticStress(false), hasLargeObjectContact(false) {}

    float exertedStress;
    float receivedStress;
    bool hasNonStaticStress;
    bool hasLargeObjectContact;
};

float CalculateObjectStress(IPhysicsObjectBody* pObject, CBaseEntity* pInputOwnerEntity, vphysics_objectstress_t* pOutput); // src: server.dll:0x8b24c0
