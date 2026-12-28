// src: public Source SDK game/server/triggers.cpp CBaseTrigger::EndTouch.
#define GAME_DLL
#include "source2/server_trigger.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/tier1/utlvector.h"

void Server_FogListFindAndRemove(void* pFogList, const CEntityHandle* pHandle); // src: server.dll:0x7e2100

// server.dll:0x970360 (481 B)
void CBaseTrigger::EndTouch(CBaseEntity* pOther) {
    if (!IsTouching(pOther))
        return;

    CBaseHandle hOther = HandleFromEntity(reinterpret_cast<const CEntityInstance*>(pOther));
    Server_FogListFindAndRemove(&m_hTouchingEntities, &hOther);

    m_OnEndTouch.FireOutput(pOther, this);

    // If there are no more entities touching this trigger, fire the lost all touches
    // Loop through the touching entities backwards. Clean out old ones, and look for existing
    bool bFoundOtherTouchee = false;
    int iSize = m_hTouchingEntities.Count();
    for (int i = iSize - 1; i >= 0; i--) {
        CBaseHandle hTouchee = m_hTouchingEntities[i];
        if (!EntityInstanceFromHandle(g_pEntityList, hTouchee))
            m_hTouchingEntities.Remove(i);
        else
            bFoundOtherTouchee = true;
    }

    if (!bFoundOtherTouchee)
        TriggerSlot226(pOther);
}
