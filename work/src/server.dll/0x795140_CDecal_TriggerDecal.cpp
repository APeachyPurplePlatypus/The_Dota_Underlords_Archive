// src: public Source SDK 2013 game/server/world.cpp (CDecal::TriggerDecal); data description of CDecal, server.dll:0x794670 (name "TriggerDecal")
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_engine_entity_ops.h"
#include "source2/gamemovement.h"
#include "source2/server_entity_think.h"
#include "source2/server_curtime.h"
#include "source2/server_effects.h"

static const float REMOVE_DELAY = 0.1f; // guess: name; the value of the public SDK
static const int WORLD_ENTITY_INDEX = 0; // guess: name; a decal without an entity lies on the world

// server.dll:0x795140 (463 B)
void CDecalOps::TriggerDecal(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) {
    CGameTrace trace; // the public SDK declares it here; the trace itself is made in FindDecalTarget
    Vector vecPosition;
    Vector vecNormal;
    Vector vecDirection;
    CBaseEntity* pEntity = FindDecalTarget(&vecPosition, &vecNormal, &vecDirection, false);
    int nEntityIndex;
    if (pEntity) {
        CEntityIndex nIndex = pEntity->GetEntityIndex();
        nEntityIndex = nIndex.Get();
    } else {
        nEntityIndex = WORLD_ENTITY_INDEX;
    }

    CBroadcastRecipientFilter filter;
    te->BSPDecal(filter, 0.0f, &vecPosition, &vecNormal, &vecDirection, nEntityIndex, m_nTexture);

    Entity_SetThink(this, &CBaseEntity::SUB_Remove, 0.0f, ThinkContextToken(), nullptr);
    Entity_SetNextThink(this, CurTime() + REMOVE_DELAY, ThinkContextToken());
}
