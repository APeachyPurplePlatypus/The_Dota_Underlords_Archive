// src: RTTI & datamap (CLogicCollisionPair, CSceneEntity, CTargetChangeGravity in server.dll);
//      str ("No parameter provided to Input DisableCollisionsWith in logic_collision_pair %s. Ignoring.\n",
//           "%s : canceled via player death\n",
//           "%s : canceled via input\n",
//           "%s : canceled via input at interrupt point\n");
//      imp (tier0.dll!?DevWarning@@YAXPEBDZZ).
// Reconstructed Source 2 server collision-pair, scene-entity & target-gravity handlers (5 functions, 497 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "include/w31_entity_io_heavy.h"

using ServerEntityInputDetail::g_szInputVariantScratch;
using ServerEntityIOHeavyDetail::CollisionPairIdentityDebugName;
using ServerEntityIOHeavyDetail::SceneEntityDeathLog;
using ServerEntityWorldDetail::CollisionPairEnableImpl;

static inline const char* ExtractVariantCStringHeavy(const CVariant& val) {
    if (val.m_type == 0x1e) {
        return val.m_pszString;
    }
    if (val.m_type == 2) {
        const char* pszRaw = val.m_pszString;
        return pszRaw ? pszRaw : "";
    }
    val.ToString(g_szInputVariantScratch, 512);
    return g_szInputVariantScratch;
}

// server.dll:0x93e350 (60 B)
void CSceneEntityDeathOps::InputCancel() {
    SceneEntityDeathLog("%s : canceled via input\n", m_iszSceneFile.m_pString ? m_iszSceneFile.m_pString : "");
    CancelPlayback();
}

// server.dll:0x93e390 (75 B)
void CSceneEntityDeathOps::InputScriptPlayerDeath() {
    if (static_cast<int32_t>(m_iPlayerDeathBehavior) == 1) {
        SceneEntityDeathLog("%s : canceled via player death\n", m_iszSceneFile.m_pString ? m_iszSceneFile.m_pString : "");
        CancelPlayback();
    }
}

// server.dll:0x93e3e0 (82 B)
void CSceneEntityDeathOps::InputCancelAtNextInterrupt() {
    if (m_nInterruptCount > 0) {
        SceneEntityDeathLog("%s : canceled via input at interrupt point\n", m_iszSceneFile.m_pString ? m_iszSceneFile.m_pString : "");
        CancelPlayback();
    } else {
        m_bCancelAtNextInterrupt = true;
    }
}

// server.dll:0x8882e0 (190 B)
void CLogicCollisionPairDisableOps::InputDisableCollisionsWith(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCStringHeavy(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    if (!symOut.m_pString) {
        DevWarning("No parameter provided to Input DisableCollisionsWith in logic_collision_pair %s. Ignoring.\n",
                   CollisionPairIdentityDebugName(m_pEntity));
        return;
    }
    m_nameAttach2 = symOut;
    CollisionPairEnableImpl(this, nullptr, inputdata.pActivator, inputdata.pCaller);
}

// server.dll:0x811310 (90 B, exact-refs)
void CTargetChangeGravityChangeOps::InputChangeGrav(inputdata_t& inputdata) {
    CBaseEntity* pActivator = static_cast<CBaseEntity*>(inputdata.pActivator);
    if (pActivator && pActivator->IsPlayer()) {
        if (m_iOldGrav != 0) {
            m_iOldGrav = static_cast<int32_t>(pActivator->m_flGravity);
        }
        pActivator->m_flGravity = static_cast<float>(m_iGravity);
    }
}
