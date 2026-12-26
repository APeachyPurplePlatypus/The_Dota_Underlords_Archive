// src: str "cl_destroy_ragdolls" and "Destroys all client-side ragdolls" (registration client.dll:0x51780);
//      RTTI .?AVC_ClientRagdoll@@.
#include "source2/client_client_ragdoll.h"
#include "source2/client_entities.h"
#include "source2/concommand.h"
#include "source2/tier1/utlvector.h"

// client.dll:0x875890
CON_COMMAND(cl_destroy_ragdolls, "Destroys all client-side ragdolls") {
    CClientEntityIterator iter(nullptr, nullptr);
    CUtlVector<C_BaseEntity*> vecRagdolls;
    while (C_BaseEntity* pEntity = iter.Next()) {
        if (dynamic_cast<C_ClientRagdoll*>(pEntity))
            vecRagdolls.AddToTail(pEntity);
    }
    for (int i = 0; i < vecRagdolls.Count(); ++i)
        UTIL_Remove(vecRagdolls[i]);
}
