// src: RTTI .?AVC_BaseEntity@@ slot 113; public Source SDK game/client/c_baseentity.cpp C_BaseEntity::DecalTrace
#include "source2/client_gamemovement.h"
#include "source2/decal_emitter_system.h"
#include "source2/hitbox.h"

// client.dll:0x25b650 (123 B)
void C_BaseEntity::DecalTrace(CGameTrace* pTrace, const char* decalName) {
    int index = decalsystem->GetDecalIndexForName(decalName);
    if (index < 0)
        return;

    int hitbox = pTrace->m_pHitbox ? pTrace->m_pHitbox->m_nHitBoxIndex : 0;
    AddDecal(pTrace->m_vStartPos, pTrace->m_vEndPos, pTrace->m_vEndPos, hitbox, index, false, *pTrace, -1, nullptr);
}
