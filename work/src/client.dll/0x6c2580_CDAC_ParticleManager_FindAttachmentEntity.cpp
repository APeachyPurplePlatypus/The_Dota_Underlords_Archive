// src: RTTI - CDAC_ParticleManager slot 10, client.dll:0x6c2580
#include "source2/client_game_particle_manager.h"
#include "source2/client_dac_npc.h"

// src: guess - use the first model with this attachment, falling back to the original entity.
C_BaseEntity* CDAC_ParticleManager::FindAttachmentEntity(C_BaseEntity* entity, const char* attachmentName) {
    if (auto* npc = dynamic_cast<C_DAC_NPC*>(entity)) {
        auto candidates = npc->GetAttachmentEntities();
        for (auto* candidate : candidates) {
            if (candidate && candidate->GetModel() && candidate->LookupAttachment(attachmentName)) {
                entity = candidate;
                break;
            }
        }
    }
    return entity;
}
