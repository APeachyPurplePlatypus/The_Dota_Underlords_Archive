// src: RTTI CBaseCombatWeapon (vtable slot 204 override, server.dll:0xefec50; CBaseEntity slot 204 is
//      server.dll:0x95180); schema CBaseEntity::m_iEFlags (+0x33c), CBaseModelEntity::m_flFadeScale (+0x5a4)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// m_flFadeScale is a CBaseModelEntity network variable (include/w166_base_entity_netvars.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w166_base_entity_netvars.h"

void FUN_00806810(CCollisionProperty* pProp); // src: server.dll:0x806810 (CCollisionProperty helper; name unknown)

class CBaseCombatWeapon : public CBaseAnimating, public IAttachmentOverride {
public:
    void FUN_007c6150(); // vtable slot 204 (server.dll:0x7c6150; name unknown)
    void FUN_007c6010(); // src: server.dll:0x7c6010 (name unknown)
};

// server.dll:0x7c6150 (117 B)
void CBaseCombatWeapon::FUN_007c6150() {
    m_iEFlags &= ~(1 << 18); // EFL bit 18 (name unknown)
    if (GetCollisionProp()) {
        FUN_00806810(GetCollisionProp());
    }
    m_flFadeScale = 0.0f;
    FUN_007c6010();
}
