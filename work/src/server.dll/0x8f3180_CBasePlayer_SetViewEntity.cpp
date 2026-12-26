// src: public Source SDK game/server/player.cpp CBasePlayer::SetViewEntity; member name and offset: schema CBasePlayer::m_hViewEntity
#include "source2/interfaces/ivengineserver2.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_handle_lookup.h"

class CBasePlayerViewOps : public CBasePlayer { // guess: name; the function belongs to CBasePlayer
public:
    void SetViewEntity(CBaseEntity* pEntity);
};

// guess: name. The entity a handle refers to; the handle travels by value (as in server_entity_iteration.h)
inline CBaseEntity* EntityFromHandle(CBaseHandle hEntity) {
    CEntityIdentity* pIdentity = IdentityFromHandle(hEntity);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// server.dll:0x8f3180 (370 B)
void CBasePlayerViewOps::SetViewEntity(CBaseEntity* pEntity) {
    if (EntityFromHandle(m_hViewEntity) != pEntity) {
        NetworkStateChanged(offsetof(CBasePlayer, m_hViewEntity), -1, ChangeAccessorFieldPathIndex_t());
        SetHandlePartsFromEntity(reinterpret_cast<CEntityHandle&>(m_hViewEntity), pEntity);
    }

    CBaseEntity* pViewEntity = EntitySystemInstance(EntitySystemHandle(m_hViewEntity));
    if (!pViewEntity)
        pViewEntity = this;

    CEntityIndex nViewEntity = pViewEntity->GetEntityIndex();
    CEntityIndex nPlayer = GetEntityIndex();
    engine->SetView(nPlayer.Get(), nViewEntity.Get());
}
