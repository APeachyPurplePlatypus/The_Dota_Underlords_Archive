// src: str "InsideTransition", "OutsideTransition"; public Source SDK game/server/triggers.cpp
//      CChangeLevel::NotifyEntitiesOutOfTransition; public Source SDK baseentity_shared.h FCAP_ values
#include "source2/server_change_level.h"
#include "source2/server_entity_iteration.h"
#include "source2/variant.h"

enum {
    FCAP_ACROSS_TRANSITION = 0x00000080, // guess: these two values, tested together (0x180)
    FCAP_FORCE_TRANSITION = 0x00000100,
    FCAP_NOTIFY_ON_TRANSITION = 0x00000200,
};

// src: server.dll:0xb17a60 (public SDK CBaseEntity::AcceptInput; here a method of the entity instance)
bool EntityAcceptInput(CBaseEntity* pEntity, const char* szInputName, CBaseEntity* pActivator, CBaseEntity* pCaller, CVariant* pValue, int outputID);

// The base class calls slot 18 GetHierarchyTransmitFlags; the SDK name of the call here is ObjectCaps.
inline int ObjectCaps(CBaseEntity* pEntity) { return pEntity->GetHierarchyTransmitFlags(); }

// server.dll:0x977550
void CChangeLevel::NotifyEntitiesOutOfTransition() {
    CBaseEntity* pEnt = NextEnt(nullptr);
    while (pEnt) {
        if (ObjectCaps(pEnt) & FCAP_NOTIFY_ON_TRANSITION) {
            CVariant emptyVariant;
            if (!(ObjectCaps(pEnt) & (FCAP_ACROSS_TRANSITION | FCAP_FORCE_TRANSITION)) || !EntityIsInTransition(pEnt))
                EntityAcceptInput(pEnt, "OutsideTransition", this, this, &emptyVariant, 0);
            else
                EntityAcceptInput(pEnt, "InsideTransition", this, this, &emptyVariant, 0);
        }
        pEnt = NextEnt(pEnt);
    }
}
