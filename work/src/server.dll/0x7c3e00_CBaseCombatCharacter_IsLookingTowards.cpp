// src: RTTI (.?AVCBaseCombatCharacter@@ slot 301 / +0x968); public Source SDK basecombatcharacter.cpp
//      CBaseCombatCharacter::IsLookingTowards(CBaseEntity*, float); reads server_entities.h read-only.
#include "source2/server_entities.h"

// src: guess - wrapper returning EyePosition via a local Vector (matches stack slot allocation in 0x7c3e00)
static inline Vector EntityEyePosition(CBaseEntity* pTarget) {
    Vector vecEye = pTarget->EyePosition();
    return vecEye;
}

// server.dll:0x7c3e00 (173 B)
bool CBaseCombatCharacter::IsLookingTowards(CBaseEntity* target, float cosTolerance) {
    return IsLookingTowards(target->WorldSpaceCenter(), cosTolerance) ||
           IsLookingTowards(EntityEyePosition(target), cosTolerance) ||
           IsLookingTowards(target->m_pGameSceneNode->GetAbsOrigin(), cosTolerance);
}
