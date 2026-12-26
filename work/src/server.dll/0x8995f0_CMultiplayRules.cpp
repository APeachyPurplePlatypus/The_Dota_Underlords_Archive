// src: RTTI (`??_7CMultiplayRules@@6B@`, `.?AVIScorer@@`, `.?AVCBaseEntity@@`);
//      schema (`work/schemas/server.dll.json`:
//      `CBaseEntity::m_pGameSceneNode` @ +0x1a0, `CGameSceneNode::m_vecAbsOrigin` @ +0x108,
//      `CGameSceneNode::m_angAbsRotation` @ +0x114, `CGameRules` 0x90, `CMultiplayRules` 0xc8);
//      str (`"*DEAD*(TEAM)"`, `"*DEAD*"`, `"SOURCE2 SAVE COMMENT"`, `"sv_gravity"`,
//           `"convar"`, `"gravity"`, `"tag"`).
// Area: game | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CMultiplayRules translation unit (multiplay_gamerules.cpp).

#include "../../include/source2/server_entities.h"

struct CAmmoDefGlobal {
    void* m_pVTable;          // +0x00
    int32_t m_nAmmoIndex;     // +0x08
    int32_t m_nAlign0C;       // +0x0c
    uint64_t m_pAmmoPool0;    // +0x10
    uint64_t m_pAmmoPool1;    // +0x18
    uint64_t m_pAmmoPool2;    // +0x20
    uint64_t m_pAmmoPool3;    // +0x28
    struct Slot_t {
        int32_t m_iPlrDmg;        // +0x00 (+0x30)
        int32_t m_iNpcDmg;        // +0x04 (+0x34)
        int32_t m_iMaxCarry;      // +0x08 (+0x38)
        int32_t m_iAlign0C;       // +0x0c (+0x3c)
        ConVar* m_pPlrDmgCvar;    // +0x10 (+0x40)
        ConVar* m_pNpcDmgCvar;    // +0x18 (+0x48)
        ConVar* m_pMaxCarryCvar;  // +0x20 (+0x50)
        int32_t m_nDamageType;    // +0x28 (+0x58)
        int32_t m_nFlags;         // +0x2c (+0x5c)
        float m_flPhysicsImpulse; // +0x30 (+0x60)
        int32_t m_nMinSplashSize; // +0x34 (+0x64)
        int32_t m_nMaxSplashSize; // +0x38 (+0x68)
        int32_t m_nTracerType;    // +0x3c (+0x6c)
        uint64_t m_nReserved40;   // +0x40 (+0x70)
    } m_Slots[32];

    int PlrDamage(int nAmmoIndex) const {
        if (nAmmoIndex < 1 || nAmmoIndex >= m_nAmmoIndex) {
            return 0;
        }
        int nDmg = m_Slots[nAmmoIndex].m_iPlrDmg;
        if (nDmg == -1) {
            ConVar* pCvar = m_Slots[nAmmoIndex].m_pPlrDmgCvar;
            if (!pCvar) {
                return 0;
            }
            return static_cast<int>(pCvar->m_pParent->m_fValue);
        }
        return nDmg;
    }

    int NPCDamage(int nAmmoIndex) const {
        if (nAmmoIndex < 1 || nAmmoIndex >= m_nAmmoIndex) {
            return 0;
        }
        int nDmg = m_Slots[nAmmoIndex].m_iNpcDmg;
        if (nDmg == -1) {
            ConVar* pCvar = m_Slots[nAmmoIndex].m_pNpcDmgCvar;
            if (!pCvar) {
                return 0;
            }
            return static_cast<int>(pCvar->m_pParent->m_fValue);
        }
        return nDmg;
    }
};
static_assert(offsetof(CAmmoDefGlobal, m_nAmmoIndex) == 0x08, "CAmmoDefGlobal::m_nAmmoIndex");
static_assert(offsetof(CAmmoDefGlobal, m_Slots) == 0x30, "CAmmoDefGlobal::m_Slots");
static_assert(sizeof(CAmmoDefGlobal::Slot_t) == 0x48, "CAmmoDefGlobal::Slot_t");

struct CMultiplayHelpers {
    static void TraceEntity(CBaseEntity* pEntity, const Vector& vecStart, const Vector& vecEnd, uint64_t mask, CGameTrace* ptr); // server.dll:0x790ff0; public Source SDK UTIL_TraceEntity
};

extern CAmmoDefGlobal g_AmmoDef; // server.dll:0x11f2680

bool CMultiplayRules::IsSkillLevel(int iLevel) {
    return GetSkillLevel() == iLevel;
}

void CMultiplayRules::WeaponTraceEntity(CBaseEntity* pEntity, const Vector& vecStart, const Vector& vecEnd, uint64_t mask, CGameTrace* ptr) {
    CMultiplayHelpers::TraceEntity(pEntity, vecStart, vecEnd, mask, ptr);
}

bool CMultiplayRules::IsEntityCountNotEqual(int nExpected) {
    return g_pGameEntitySystem->GetEntityCount() != nExpected;
}

float CMultiplayRules::GetAmmoDamage(CBaseEntity* pAttacker, CBaseEntity* pVictim, int nAmmoType) {
    (void)pVictim;
    if (pAttacker->IsPlayer()) {
        return static_cast<float>(g_AmmoDef.PlrDamage(nAmmoType));
    }
    return static_cast<float>(g_AmmoDef.NPCDamage(nAmmoType));
}

const char* CMultiplayRules::GetChatPrefix(bool bTeamOnly, CBaseEntity* pPlayer) {
    if (pPlayer && !pPlayer->IsAlive()) {
        if (bTeamOnly) {
            return "*DEAD*(TEAM)";
        }
        return "*DEAD*";
    }
    return "";
}

CUtlStringOwned CMultiplayRules::GetSaveComment() {
    CUtlStringOwned strComment;
    strComment.Set(gpGlobals->m_pszMapName);
    if (strComment.Length() > 0) {
        return strComment;
    }
    return CUtlStringOwned("SOURCE2 SAVE COMMENT");
}

int CMultiplayRules::Damage_GetTimeBasedExtended() {
    return Damage_GetTimeBased() | 0x1804829;
}

bool CMultiplayRules::Damage_IsTimeBased(int iDmgType) {
    return (iDmgType & Damage_GetTimeBased()) != 0;
}

bool CMultiplayRules::Damage_ShouldGibCorpse(int iDmgType) {
    return (iDmgType & Damage_GetShouldGibCorpse()) != 0;
}

bool CMultiplayRules::Damage_ShowOnHUD(int iDmgType) {
    return (iDmgType & Damage_GetShowOnHud()) != 0;
}

bool CMultiplayRules::Damage_NoPhysicsForce(int iDmgType) {
    return (iDmgType & Damage_GetNoPhysicsForce()) != 0;
}

bool CMultiplayRules::Damage_ShouldNotBleed(int iDmgType) {
    return (iDmgType & Damage_GetShouldNotBleed()) != 0;
}

CBasePlayer* CMultiplayRules::GetDeathScorer(CBaseEntity* pKiller, CBaseEntity* pInflictor, CBaseEntity* pVictim) {
    if (!pKiller) {
        return nullptr;
    }
    if (pKiller->Classify() == 1) {
        return static_cast<CBasePlayer*>(pKiller);
    }
    IScorer* pScorer = dynamic_cast<IScorer*>(pKiller);
    if (pScorer) {
        CBasePlayer* pRes = static_cast<CBasePlayer*>(pScorer->GetScorer());
        if (pRes) {
            return pRes;
        }
    }
    pScorer = dynamic_cast<IScorer*>(pInflictor);
    if (pScorer) {
        CBasePlayer* pRes = static_cast<CBasePlayer*>(pScorer->GetScorer());
        if (pRes) {
            return pRes;
        }
    }
    return nullptr;
}

Vector CMultiplayRules::VecWeaponRespawnSpot(CBaseCombatWeapon* pWeapon) {
    CGameSceneNode* pNode = pWeapon->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return pNode->m_vecAbsOrigin;
}

float CMultiplayRules::FlItemRespawnTime() {
    return (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 30.0f;
}

QAngle CMultiplayRules::VecItemRespawnSpotAngles(CBaseEntity* pItem) {
    CGameSceneNode* pNode = pItem->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return pNode->m_angAbsRotation;
}

bool CMultiplayRules::IsMultiplayer() {
    return GetGameType() == 1;
}

void CMultiplayRules::GetTaggedConVarList(KeyValuesRules* pCvarTagList) {
    KeyValuesRules* pGravity = new KeyValuesRules("sv_gravity");
    pGravity->SetString("convar", "sv_gravity");
    pGravity->SetString("tag", "gravity");
    pCvarTagList->AddSubKey(pGravity);
}
