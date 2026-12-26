// src: RTTI & datamap (CFogController, CFuncOccluder, CPointCommentaryNode, CCommentaryAuto,
//                      CFuncTimescale, CDynamicLight, CTargetChangeGravity, CInventoryManager in server.dll).
// Reconstructed Source 2 server fog, occluder, commentary, timescale, light & inventory ops (14 functions, 1,045 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "include/w30_entity_fog_nav_ops.h"

using ServerEntityFogNavDetail::CFogParamsNet;
using ServerEntityFogNavDetail::FogColor32;
using ServerEntityFogNavDetail::FogColorInputData;
using ServerEntityFogNavDetail::g_ServerGameTimescale;

// 0x1298bdc, declared file-local as in shipped entity TUs (its address never escapes).
static int32_t s_nEntityUpdateTransmitStateDepth; // src: server.dll:0x1298bdc

// server.dll:0x3ca630 (68 B, exact-refs)
void CFogControllerColorOps::InputSetColor(const FogColorInputData& inputdata) {
    FogColor32 cVal = inputdata.m_Value.m_Color;
    if (m_fog.colorPrimary != cVal.m_uRgba) {
        m_fog.NetworkStateChanged(offsetof(CFogParamsNet, colorPrimary), -1, ChangeAccessorFieldPathIndex_t());
        m_fog.colorPrimary = cVal.m_uRgba;
    }
}

// server.dll:0x3ca680 (68 B, exact-refs)
void CFogControllerColorOps::InputSetColorSecondary(const FogColorInputData& inputdata) {
    FogColor32 cVal = inputdata.m_Value.m_Color;
    if (m_fog.colorSecondary != cVal.m_uRgba) {
        m_fog.NetworkStateChanged(offsetof(CFogParamsNet, colorSecondary), -1, ChangeAccessorFieldPathIndex_t());
        m_fog.colorSecondary = cVal.m_uRgba;
    }
}

// server.dll:0x3cad10 (75 B, exact-refs)
void CFogControllerColorOps::InputSetColorLerpTo(const FogColorInputData& inputdata) {
    m_iChangedVariables |= 1;
    FogColor32 cVal = inputdata.m_Value.m_Color;
    if (m_fog.colorPrimaryLerpTo != cVal.m_uRgba) {
        m_fog.NetworkStateChanged(offsetof(CFogParamsNet, colorPrimaryLerpTo), -1, ChangeAccessorFieldPathIndex_t());
        m_fog.colorPrimaryLerpTo = cVal.m_uRgba;
    }
}

// server.dll:0x3cad60 (75 B, exact-refs)
void CFogControllerColorOps::InputSetColorSecondaryLerpTo(const FogColorInputData& inputdata) {
    m_iChangedVariables |= 2;
    FogColor32 cVal = inputdata.m_Value.m_Color;
    if (m_fog.colorSecondaryLerpTo != cVal.m_uRgba) {
        m_fog.NetworkStateChanged(offsetof(CFogParamsNet, colorSecondaryLerpTo), -1, ChangeAccessorFieldPathIndex_t());
        m_fog.colorSecondaryLerpTo = cVal.m_uRgba;
    }
}

// server.dll:0x7078b0 (80 B)
void CFuncOccluderOps::InputEnable() {
    SetEffects(m_fEffects & ~0x20u);
    m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60u;
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nEntityUpdateTransmitStateDepth;
        UpdateTransmitState();
        --s_nEntityUpdateTransmitStateDepth;
    }
}

// server.dll:0x707900 (73 B)
void CFuncOccluderOps::InputDisable() {
    SetEffects(m_fEffects | 0x20u);
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nEntityUpdateTransmitStateDepth;
        UpdateTransmitState();
        --s_nEntityUpdateTransmitStateDepth;
    }
}

// server.dll:0x8102d0 (80 B)
void CPointCommentaryNodeDisableOps::InputDisable() {
    m_bDisabled = true;
    SetEffects(m_fEffects | 0x20u);
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nEntityUpdateTransmitStateDepth;
        UpdateTransmitState();
        --s_nEntityUpdateTransmitStateDepth;
    }
}

// server.dll:0x810790 (79 B)
void CCommentaryAutoOps::InputMultiplayerSpawned() {
    m_OnCommentaryMultiplayerSpawn.FireOutput(nullptr, this);
}

// server.dll:0x846050 (81 B)
void CFuncTimescaleOps::InputStart() {
    if (!m_isStarted) {
        g_ServerGameTimescale.SetDesiredTimescale(m_flDesiredTimescale, m_flAcceleration, m_flMinBlendRate, m_flBlendDeltaMultiplier);
        m_isStarted = true;
    }
}

// server.dll:0x8460b0 (81 B)
void CFuncTimescaleOps::InputStop() {
    if (m_isStarted) {
        g_ServerGameTimescale.SetDesiredTimescale(1.0f, m_flAcceleration, m_flMinBlendRate, m_flBlendDeltaMultiplier);
        m_isStarted = false;
    }
}

// server.dll:0x846110 (43 B)
void CFuncTimescaleOps::InputReset() {
    if (m_isStarted) {
        g_ServerGameTimescale.ResetTimescale();
        m_isStarted = false;
    }
}

// server.dll:0x8183d0 (77 B, exact-refs)
void CDynamicLightOps::InputTurnOff() {
    if (m_Flags != 3) {
        NetworkStateChanged(offsetof(CDynamicLightOps, m_Flags), -1, ChangeAccessorFieldPathIndex_t());
        m_Flags = 3;
    }
    m_On = false;
}

// server.dll:0x811370 (67 B, exact-refs)
void CTargetChangeGravityOps::InputResetGrav(inputdata_t& inputdata) {
    CBaseEntity* pActivator = static_cast<CBaseEntity*>(inputdata.pActivator);
    if (pActivator && pActivator->IsPlayer()) {
        pActivator->m_flGravity = static_cast<float>(m_iOldGrav);
    }
}

// server.dll:0x99ae20 (98 B, exact-refs)
CPlayerInventory* CServerInventoryManagerOps::GetInventoryForAccount(uint32_t unAccountID) {
    for (int i = 0; i < m_vecInventories.m_Size; ++i) {
        CPlayerInventory* pInv = m_vecInventories.m_Memory.m_pMemory[i];
        if (pInv->GetOwner().GetAccountID() == unAccountID) {
            return pInv;
        }
    }
    return nullptr;
}
