// src: public Source SDK game/server/logicentities.cpp CLogicBranchList::Input_OnLogicBranchRemoved.
#define GAME_DLL
#include "include/w185_logic_branch_list.h"
#include "source2/entity_handle_parts.h"
#include "source2/entity_io.h"
#include "include/entity_handle_vector_find.h"

// server.dll:0x888f20 (382 B)
void CLogicBranchList::Input_OnLogicBranchRemoved(inputdata_t& inputdata) {
    CBaseHandle hActivator;
    SetHandlePartsFromEntity(hActivator, inputdata.pActivator);
    int nIndex = FindEntity(m_LogicBranchList, hActivator);
    if (nIndex != -1)
        m_LogicBranchList.FastRemove(nIndex);

    // See if this logic_branch's deletion has caused a change
    DoTest(static_cast<CBaseEntity*>(inputdata.pActivator));
}
