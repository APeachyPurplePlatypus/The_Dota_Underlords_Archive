// client.dll:0x632710 (192 B)
// src: RTTI C_EconWearable vtable client.dll:0xeb9518 slot 7 (OnSpawn); schema client.dll C_EconEntity::m_AttributeManager
//      (+0xa60), CAttributeManager::m_ProviderType (+0x44), C_BaseEntity::m_iEFlags (+0x2b8); Source SDK econ_wearable.cpp
//      CEconWearable::Spawn / econ_entity.cpp InitializeAttributes for the names.
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_dac_wearable.h"

enum : uint32_t { PROVIDER_WEAPON = 1 };              // Source SDK attributeprovidertypes_t
enum : int32_t { EFL_USE_PARTITION_WHEN_NOT_SOLID = 1 << 18 }; // public Source SDK shareddefs.h
constexpr float CLIENT_THINK_ALWAYS = -1293.0f;       // Source SDK iclientthinkable.h

void C_EconWearable::OnSpawn(CEntityKeyValues* pKeyValues) {
    m_AttributeManager.InitializeAttributes(this);
    if (m_AttributeManager.m_ProviderType != PROVIDER_WEAPON) {
        m_AttributeManager.m_ProviderType = PROVIDER_WEAPON;
    }
    SetupItemAttributes();
    BaseAnimatingOnSpawn(pKeyValues);
    m_iEFlags &= ~EFL_USE_PARTITION_WHEN_NOT_SOLID;
    if (GetCollisionProp()) {
        GetCollisionProp()->UpdatePartition();
    }
    if (IsEntityInterpolating()) {
        g_DacWearableThinkList.SetNextClientThink(GetEntityHandle(), 0, &DacWearable_ClientThinkThunk, CLIENT_THINK_ALWAYS);
    }
}
