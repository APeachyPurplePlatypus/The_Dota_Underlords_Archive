// src: public Source SDK game/server/physconstraint.cpp CKeepUpright::Activate; RTTI .?AVCKeepUpright@@ slot 9.
#include "source2/server_keep_upright.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_phys_world.h"

void Server_RemoveEntity(CGameEntitySystem* pEntitySystem, CBaseEntity* pEntity); // src: server.dll:0xb2b7e0

inline void UTIL_Remove(CBaseEntity* pEntity) { Server_RemoveEntity(g_pGameEntitySystem, pEntity); }

// server.dll:0x8a1a60 (346 B)
void CKeepUpright::Activate(int nActivateType) {
    BaseClass::Activate(nActivateType);

    if (!m_pController) {
        // This case occurs when restoring
        IPhysicsObjectBody* pPhys;
        if (!HandleIdentity(g_pEntityList, m_attachedObject)) {
            pPhys = FindPhysicsObjectByName(m_nameAttach.String(), this);
        } else {
            CBaseEntity* pAttached = EntityInstanceFromHandle(g_pEntityList, m_attachedObject);
            pPhys = VPhysicsGetObject(pAttached);
        }

        if (!pPhys) {
            UTIL_Remove(this);
            return;
        }

        m_pController = GetPhysicsWorld(this)->CreateMotionController(this);
        m_pController->AttachObject(pPhys, false);
    } else {
        m_pController->SetEventHandler(this);
    }
}
