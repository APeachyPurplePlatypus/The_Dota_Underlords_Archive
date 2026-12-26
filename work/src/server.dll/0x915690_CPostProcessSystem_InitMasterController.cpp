// src: RTTI .?AVCPostProcessSystem@@; public Source SDK game/server/postprocesscontroller.cpp CPostProcessSystem::InitMasterController,
//      with the entity iterator of Source 2; called by LevelInitPostEntity (server.dll:0x9157a0)
#include "../../include/source2/server_entity_handle_lookup.h"
#include "../../include/source2/entity_handle_parts.h"
#include "../../include/source2/entity_instance_iter.h"

#define SF_POSTPROCESS_MASTER 0x0001 // public Source SDK postprocesscontroller.cpp

class CPostProcessSystem {
public:
    void InitMasterController();

    uint8_t m_aGameSystem[0x24];     // +0x00 // RULE-EXCEPTION: filler-member, the game system and event listener bases
    CBaseHandle m_hMasterController; // +0x24
};

// server.dll:0x915690 (252 B)
void CPostProcessSystem::InitMasterController() {
    EntityInstanceByClassIter_t iter("postprocess_controller");
    for (CEntityInstance* pEntity = iter.Next(); pEntity; pEntity = iter.Next()) {
        CBaseEntity* pController = static_cast<CBaseEntity*>(pEntity);
        if (!EntityOfHandle(m_hMasterController))
            SetHandlePartsFromEntity(m_hMasterController, pController);
        else if (pController->m_spawnflags & SF_POSTPROCESS_MASTER)
            SetHandlePartsFromEntity(m_hMasterController, pController);
    }
}
