// src: RTTI - CDACServerGCSystem, ISharedObjectListener slot 2
// src: str - SODestroyed type = %d owner = %s event=%d
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_gcsystem.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/econ_item.h"

void CDACServerGCSystem::SODestroyed(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) {
    char buffer[128];
    Msg("SODestroyed type = %d owner = %s event=%d\n", pObject->GetTypeID(), Server_RenderSOID(buffer, owner), eEvent);
    // The listener queries the type again before dispatch, discarding the result.
    (void)pObject->GetTypeID();
    OnSharedObjectChanged(owner, pObject, 2);
}
