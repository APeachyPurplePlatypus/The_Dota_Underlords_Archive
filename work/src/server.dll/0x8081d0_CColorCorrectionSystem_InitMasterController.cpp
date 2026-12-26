// src: RTTI .?AVCColorCorrectionSystem@@; public Source SDK game/server/colorcorrection.cpp CColorCorrectionSystem::InitMasterController,
//      with the entity iterator of Source 2; the class name is the string at server.dll:0xe43928
#include "../../include/source2/server_entity_handle_lookup.h"
#include "../../include/source2/server_color_correction_system.h"
#include "../../include/source2/entity_handle_parts.h"
#include "../../include/source2/entity_instance_iter.h"

#define SF_COLORCORRECTION_MASTER 0x0001 // public Source SDK colorcorrection.cpp

// server.dll:0x8081d0 (252 B)
void CColorCorrectionSystem::InitMasterController() {
    EntityInstanceByClassIter_t iter("color_correction");
    for (CEntityInstance* pEntity = iter.Next(); pEntity; pEntity = iter.Next()) {
        CBaseEntity* pController = static_cast<CBaseEntity*>(pEntity);
        if (!EntityOfHandle(m_hMasterController))
            SetHandlePartsFromEntity(m_hMasterController, pController);
        else if (pController->m_spawnflags & SF_COLORCORRECTION_MASTER)
            SetHandlePartsFromEntity(m_hMasterController, pController);
    }
}
