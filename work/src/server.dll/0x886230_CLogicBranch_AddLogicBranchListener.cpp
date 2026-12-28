// src: public Source SDK game/server/logicentities.cpp CLogicBranch::AddLogicBranchListener.
#define GAME_DLL
#include "include/w185_logic_branch.h"
#include "source2/entity_handle_parts.h"
#include "include/entity_handle_vector_find.h"

// server.dll:0x886230 (558 B)
void CLogicBranch::AddLogicBranchListener(CBaseEntity* pEntity) {
    const CEntityInstance* pListener = reinterpret_cast<const CEntityInstance*>(pEntity);
    CBaseHandle hListener;
    SetHandlePartsFromEntity(hListener, pListener);
    if (FindEntity(m_Listeners, hListener) == -1)
        m_Listeners.AddToTail(CHandle<CBaseEntity>(HandleFromEntity(pListener)));
}
