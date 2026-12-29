// src: RTTI (.?AVCLogicNavigation@@, vtable 0xf3e248 slot 10); server.dll:0x879a60 (179 B).
//      public Source SDK game/server/logic_navigation.cpp CLogicNavigation::UpdateOnRemove.
#include "source2/server_logic_navigation.h"
#include "source2/server_entities.h"

extern void BaseEntityUpdateOnRemove(CBaseEntity* pSelf); // src: server.dll:0x7d5ab0 (CBaseEntity::UpdateOnRemove)

void CLogicNavigation::UpdateOnRemove() {
    if (m_isOn) {
        RemoveListenerEntity(g_pWorldEntitySystem, this);
    }
    BaseEntityUpdateOnRemove(this);
}
