// src: RTTI CGameSurfacePropertiesList (vtable slot 2, server.dll:0x753550);
//      str "maxspeedfactor", "jumpfactor", "isstairs", "legacymaterialtag", "climbable", "gamematerial",
//      "bulletPenetrationDistanceModifier", "bulletPenetrationDamageModifier".
// Reads one surface's game properties from its KeyValues3 block, keeping the current value (copied from the base
// surface by slot 1) as the default of every key.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w202_surface_properties.h"

void CGameSurfacePropertiesList::ApplySurfaceKV3(int nIdx, KeyValues3* pKV)
{
    CGameSurfaceProperties& props = m_Data[nIdx];

    props.m_flMaxSpeedFactor = pKV->GetMemberFloat(CKV3MemberName(0xcd6c188fu, "maxspeedfactor"), props.m_flMaxSpeedFactor);
    props.m_flJumpFactor = pKV->GetMemberFloat(CKV3MemberName(0xdecf595eu, "jumpfactor"), props.m_flJumpFactor);
    props.m_bIsStairs = pKV->GetMemberBool(CKV3MemberName(0xda821725u, "isstairs"), props.m_bIsStairs);

    if (KeyValues3* pTag = pKV->FindMemberStatic(0x5644f380u, "legacymaterialtag"))
        props.m_LegacyMaterialTag = CUtlStringToken(pTag->GetStringWithDefault(""));

    props.m_bClimbable = pKV->GetMemberBool(CKV3MemberName(0x97994227u, "climbable"), props.m_bClimbable);

    if (KeyValues3* pMaterial = pKV->FindMemberStatic(0x11987413u, "gamematerial")) {
        const char* pszMaterial = pMaterial->GetStringWithDefault("");
        int nMaterial = V_atoi(pszMaterial);
        if (nMaterial < 1 || nMaterial > 15)
            nMaterial = pszMaterial[0];
        props.m_nGameMaterial = (uint16_t)nMaterial;
    }

    props.m_flBulletPenetrationDistanceModifier = pKV->GetMemberFloat(CKV3MemberName(0xa3e47957u, "bulletPenetrationDistanceModifier"), props.m_flBulletPenetrationDistanceModifier);
    props.m_flBulletPenetrationDamageModifier = pKV->GetMemberFloat(CKV3MemberName(0x2bb70753u, "bulletPenetrationDamageModifier"), props.m_flBulletPenetrationDamageModifier);
}
