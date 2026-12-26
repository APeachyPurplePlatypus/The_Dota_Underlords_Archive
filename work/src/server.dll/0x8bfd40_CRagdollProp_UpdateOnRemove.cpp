// src: RTTI - CRagdollProp, primary vtable slot 10, server.dll:0x8bfd40
#include "include/entity_update_on_remove.h"

// src: guess - release ragdoll state before CBaseEntity::UpdateOnRemove.
void CRagdollProp::UpdateOnRemove()
{
    ClearPrimaryActivationState();
    ClearSecondaryActivationState();
    NetworkStateChanged(offsetof(CRagdollProp, m_hRagdollSource), -1, ChangeAccessorFieldPathIndex_t());
    if (m_bHasAnimGraphCache)
        m_bHasAnimGraphCache = false;
    RagdollGlowDestroy(m_Glow, false);
    BaseEntity_UpdateOnRemove(this);
}
