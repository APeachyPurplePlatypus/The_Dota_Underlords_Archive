// src: RTTI .?AVCBaseCombatWeapon@@ slot 344 (+0xac0); .?AVFileWeaponInfo_t@@ (server.dll:0xef9c20);
//      public Source SDK game/shared/basecombatweapon_shared.cpp CBaseCombatWeapon::GetWpnData & weapon_parse.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/weapon_parse.h"

// server.dll:0x7c6de0 (356 B)
const FileWeaponInfo_t& CBaseCombatWeapon::GetWpnData() const {
    static GameFileWeaponInfo_t s_DefaultWeaponInfo;
    return m_pWeaponInfo ? *static_cast<const FileWeaponInfo_t*>(m_pWeaponInfo) : s_DefaultWeaponInfo;
}
