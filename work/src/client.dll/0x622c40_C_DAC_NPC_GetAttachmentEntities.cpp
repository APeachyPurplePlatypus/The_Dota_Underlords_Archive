#include "source2/client_dac_npc.h"
#include "include/w193_entity_lookup.h"

// src: guess - the caller skips invalid handles and keeps nulls for unresolved attachments.
static CEntityIdentity* AttachmentIdentity(CBaseHandle handle)
{
    if (handle.m_Index == 0xfffffffeu)
        return nullptr;
    int index = EntitySystemEntryIndex(handle);
    auto* chunk = g_pEntityList->m_pChunks[index / 512];
    if (!chunk)
        return nullptr;
    auto* identity = &chunk[index % 512];
    if (!identity || identity->m_EHandle != handle.m_Index)
        return nullptr;
    return identity;
}

// src: guess - client entity instance from the shared identity representation.
static C_BaseAnimating* ResolveAttachment(CBaseHandle handle)
{
    auto* identity = AttachmentIdentity(handle);
    return identity ? reinterpret_cast<C_BaseAnimating*>(identity->m_pInstance) : nullptr;
}

// src: guess - client.dll:0x622c40 returns attachment candidates to the particle manager.
CUtlVector<C_BaseAnimating*> C_DAC_NPC::GetAttachmentEntities()
{
    CUtlVector<C_BaseAnimating*> entities;
    for (auto handle : m_vecAttachmentEntities) {
        if (handle.IsValid())
            entities.AddToTail(ResolveAttachment(handle));
    }
    return entities;
}
