// CGameParticleManager::LookupAttachment: the number of an attachment of the entity's model, 0 without one.
// src: RTTI CGameParticleManager slot 7
#include "source2/server_entities.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/skeleton_attachment_lookup.h"

// server.dll:0x722580 (230 B)
uint8_t CGameParticleManager::LookupAttachment(CBaseEntity* pEntity, const char* pszAttachment) {
    return pEntity->m_pGameSceneNode->GetSkeletonInstance()->LookupAttachment(pszAttachment);
}
