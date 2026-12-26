// src: RTTI & datamap (CSoundEventEntity, CPointCommentaryNode, CDynamicLight, CTriggerBrush,
//                      CSoundOpvarSetPointEntity, CEnvPlayerSurfaceTrigger,
//                      CEnvVolumetricFogController, CFuncRotating input & think handlers in server.dll).
// Reconstructed Source 2 server entity I/O & think handlers (10 functions, 910 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "include/w31_entity_io_handlers.h"

using ServerEntityInputDetail::g_szInputVariantScratch;
using ServerEntityIOHandlersDetail::NumericInputData;
using ServerEntityIOHandlersDetail::NumericVariant;
using ServerEntityIOHandlersDetail::ParseVariantAngle3;
using ServerEntityIOHandlersDetail::SoundEventEntityRefreshSound;
using ServerEntityIOHandlersDetail::TriggerBrushOnFlagsChanged;

// 0x1298bdc, declared file-local as in shipped entity TUs (its address never escapes).
static int32_t s_nCommentaryUpdateTransmitDepth; // src: server.dll:0x1298bdc

static inline const char* ExtractVariantCStringEntityIO(const CVariant& val) {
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

static inline int32_t ExtractVariantIntEntityIO(const NumericVariant& val) {
    if (val.m_nType == 1) {
        return static_cast<int32_t>(val.m_flValue);
    }
    if (val.m_nType == 0x22) {
        return static_cast<int32_t>(val.m_dValue);
    }
    return val.m_nInt;
}

// server.dll:0x95c080 (80 B)
void CSoundEventEntityIOOps::SoundFinishedThink() {
    m_onSoundFinished.m_Base.FireOutput(this, this);
}

// server.dll:0x95b1b0 (121 B)
void CSoundEventEntityIOOps::InputSetSoundName(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCStringEntityIO(inputdata.value);
    {
        CUtlSymbolLarge symOut = AllocPooledString(pszVal);
        m_iszSoundName = symOut;
    }
    SoundEventEntityRefreshSound(this);
}

// server.dll:0x810270 (87 B)
void CPointCommentaryNodeEnableOps::InputEnable() {
    m_bDisabled = false;
    SetEffects(m_fEffects & ~0x20u);
    m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60u;
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nCommentaryUpdateTransmitDepth;
        UpdateTransmitState();
        --s_nCommentaryUpdateTransmitDepth;
    }
}

// server.dll:0x818370 (89 B, exact-refs)
void CDynamicLightTurnOnOps::InputTurnOn() {
    if (m_Flags != m_ActualFlags) {
        NetworkStateChanged(offsetof(CDynamicLightTurnOnOps, m_Flags), -1, ChangeAccessorFieldPathIndex_t());
        m_Flags = m_ActualFlags;
    }
    m_On = true;
}

// server.dll:0x895fc0 (97 B)
void CTriggerBrushToggleOps::InputEnable() {
    uint32_t nOldFlags = m_fFlags;
    uint32_t nNewFlags = nOldFlags & ~(1u << 22);
    if (nOldFlags != nNewFlags) {
        NetworkStateChanged(offsetof(CBaseEntity, m_fFlags), -1, ChangeAccessorFieldPathIndex_t());
        m_fFlags = nNewFlags;
    }
    TriggerBrushOnFlagsChanged(this, nOldFlags, m_fFlags);
}

// server.dll:0x896030 (97 B)
void CTriggerBrushToggleOps::InputDisable() {
    uint32_t nOldFlags = m_fFlags;
    uint32_t nNewFlags = nOldFlags | (1u << 22);
    if (nOldFlags != nNewFlags) {
        NetworkStateChanged(offsetof(CBaseEntity, m_fFlags), -1, ChangeAccessorFieldPathIndex_t());
        m_fFlags = nNewFlags;
    }
    TriggerBrushOnFlagsChanged(this, nOldFlags, m_fFlags);
}

// server.dll:0x94f800 (97 B, exact-refs)
void CSoundOpvarSetPointInputOps::InputSetOpvarIndex(const NumericInputData& inputdata) {
    int32_t nVal = ExtractVariantIntEntityIO(inputdata.m_Value);
    int32_t& rOpvarIndex = *reinterpret_cast<int32_t*>(&m_iOpvarIndex);
    if (rOpvarIndex != nVal) {
        NetworkStateChanged(offsetof(CSoundOpvarSetPointEntity, m_iOpvarIndex), -1, ChangeAccessorFieldPathIndex_t());
        rOpvarIndex = nVal;
    }
}

// server.dll:0x823c30 (102 B)
void CEnvPlayerSurfaceTriggerOps::UpdateMaterialThink() {
    if (m_iCurrentGameMaterial == m_iTargetGameMaterial) {
        m_OnSurfaceChangedToTarget.FireOutput(nullptr, this);
    } else {
        m_OnSurfaceChangedFromTarget.FireOutput(nullptr, this);
    }
}

// server.dll:0x3c9230 (69 B, exact-refs)
void CEnvVolumetricFogControllerRefreshOps::InputForceRefresh() {
    int32_t nNext = m_nForceRefreshCount + 1;
    if (m_nForceRefreshCount != nNext) {
        NetworkStateChanged(offsetof(CEnvVolumetricFogController, m_nForceRefreshCount), -1, ChangeAccessorFieldPathIndex_t());
        m_nForceRefreshCount = nNext;
    }
}

// server.dll:0x7f97e0 (71 B)
void CFuncRotatingStartPosOps::InputSetStartPos(inputdata_t& inputdata) {
    QAngle angStart;
    ParseVariantAngle3(&inputdata.value, &angStart);
    m_angStart.x = angStart.x;
    m_angStart.y = angStart.y;
    m_angStart.z = angStart.z;
}
