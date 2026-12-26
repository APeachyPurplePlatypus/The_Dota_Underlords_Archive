// src: RTTI & datamap (CBaseEntity::InputFireUser1..4, CLogicMeasureMovement,
//                      CPointWorldText, CFuncNavBlocker, CPointClientUIWorldTextPanel,
//                      CLogicGameEventListener, CEnvProjectedTexture,
//                      CEnvVolumetricFogController, CLightGlow input handlers in server.dll).
// Reconstructed Source 2 server entity user-output, measure-movement, toggle, bool & color input handlers (17 functions, 1,629 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "include/w30_entity_user_inputs.h"

// g_szInputVariantScratch: the global declared by source2/entity_io.h (same object, server.dll:0x125e370)
using ServerEntityUserInputsDetail::AllocMeasurePooledString;
using ServerEntityUserInputsDetail::EntityColor32;
using ServerEntityUserInputsDetail::EntityTypedInputData;
using ServerEntityUserInputsDetail::MeasureMovementSetMeasureReference;
using ServerEntityUserInputsDetail::MeasureMovementSetTarget;
using ServerEntityUserInputsDetail::MeasureMovementSetTargetReference;

static inline const char* ExtractVariantCStringUserInput(const CVariant& val) {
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

// server.dll:0x7dd5b0 (80 B)
void CBaseEntityUserInputOps::InputFireUser1(inputdata_t& inputdata) {
    m_OnUser1.FireOutput(static_cast<CBaseEntity*>(inputdata.pActivator), this);
}

// server.dll:0x7dd600 (80 B)
void CBaseEntityUserInputOps::InputFireUser2(inputdata_t& inputdata) {
    m_OnUser2.FireOutput(static_cast<CBaseEntity*>(inputdata.pActivator), this);
}

// server.dll:0x7dd650 (80 B)
void CBaseEntityUserInputOps::InputFireUser3(inputdata_t& inputdata) {
    m_OnUser3.FireOutput(static_cast<CBaseEntity*>(inputdata.pActivator), this);
}

// server.dll:0x7dd6a0 (80 B)
void CBaseEntityUserInputOps::InputFireUser4(inputdata_t& inputdata) {
    m_OnUser4.FireOutput(static_cast<CBaseEntity*>(inputdata.pActivator), this);
}

// server.dll:0x878fb0 (200 B)
void CLogicMeasureMovementInputOps::InputSetMeasureReference(inputdata_t& inputdata) {
    m_strMeasureReference.m_pString = AllocMeasurePooledString(ExtractVariantCStringUserInput(inputdata.value)).m_pString;
    MeasureMovementSetMeasureReference(this, ExtractVariantCStringUserInput(inputdata.value));
}

// server.dll:0x879080 (200 B)
void CLogicMeasureMovementInputOps::InputSetTarget(inputdata_t& inputdata) {
    m_target.m_pString = AllocMeasurePooledString(ExtractVariantCStringUserInput(inputdata.value)).m_pString;
    MeasureMovementSetTarget(this, ExtractVariantCStringUserInput(inputdata.value));
}

// server.dll:0x879150 (200 B)
void CLogicMeasureMovementInputOps::InputSetTargetReference(inputdata_t& inputdata) {
    m_strTargetReference.m_pString = AllocMeasurePooledString(ExtractVariantCStringUserInput(inputdata.value)).m_pString;
    MeasureMovementSetTargetReference(this, ExtractVariantCStringUserInput(inputdata.value));
}

// server.dll:0x911490 (75 B, exact-refs)
void CPointWorldTextToggleOps::InputToggle() {
    bool bNew = !m_bEnabled;
    if (m_bEnabled != bNew) {
        NetworkStateChanged(offsetof(CPointWorldText, m_bEnabled), -1, ChangeAccessorFieldPathIndex_t());
        m_bEnabled = bNew;
    }
}

// server.dll:0x0a0210 (75 B, exact-refs)
void CFuncNavBlockerToggleOps::InputToggle() {
    bool bNew = !m_bDisabled;
    if (m_bDisabled != bNew) {
        NetworkStateChanged(offsetof(CFuncNavBlockerOpsBase, m_bDisabled), -1, ChangeAccessorFieldPathIndex_t());
        m_bDisabled = bNew;
    }
}

// server.dll:0x877880 (75 B, exact-refs)
void CLogicGameEventListenerToggleOps::InputToggle() {
    bool bNew = !m_bEnabled;
    if (m_bEnabled != bNew) {
        NetworkStateChanged(offsetof(CLogicGameEventListener, m_bEnabled), -1, ChangeAccessorFieldPathIndex_t());
        m_bEnabled = bNew;
    }
}

// server.dll:0x825c60 (70 B, exact-refs)
void CEnvProjectedTextureBoolOps::InputSetCameraSpace(const EntityTypedInputData& inputdata) {
    bool bVal = inputdata.m_Value.m_bValue;
    bool& bField = *reinterpret_cast<bool*>(&m_bCameraSpace);
    if (bField != bVal) {
        NetworkStateChanged(offsetof(CEnvProjectedTexture, m_bCameraSpace), -1, ChangeAccessorFieldPathIndex_t());
        bField = bVal;
    }
}

// server.dll:0x825cb0 (70 B, exact-refs)
void CEnvProjectedTextureBoolOps::InputSetLightOnlyTarget(const EntityTypedInputData& inputdata) {
    bool bVal = inputdata.m_Value.m_bValue;
    if (m_bLightOnlyTarget != bVal) {
        NetworkStateChanged(offsetof(CEnvProjectedTexture, m_bLightOnlyTarget), -1, ChangeAccessorFieldPathIndex_t());
        m_bLightOnlyTarget = bVal;
    }
}

// server.dll:0x825d00 (70 B, exact-refs)
void CEnvProjectedTextureBoolOps::InputSetLightWorld(const EntityTypedInputData& inputdata) {
    bool bVal = inputdata.m_Value.m_bValue;
    if (m_bLightWorld != bVal) {
        NetworkStateChanged(offsetof(CEnvProjectedTexture, m_bLightWorld), -1, ChangeAccessorFieldPathIndex_t());
        m_bLightWorld = bVal;
    }
}

// server.dll:0x825d50 (70 B, exact-refs)
void CEnvProjectedTextureBoolOps::InputEnableShadows(const EntityTypedInputData& inputdata) {
    bool bVal = inputdata.m_Value.m_bValue;
    if (m_bEnableShadows != bVal) {
        NetworkStateChanged(offsetof(CEnvProjectedTexture, m_bEnableShadows), -1, ChangeAccessorFieldPathIndex_t());
        m_bEnableShadows = bVal;
    }
}

// server.dll:0x825da0 (67 B, exact-refs)
void CEnvProjectedTextureBoolOps::InputSetLightColor(const EntityTypedInputData& inputdata) {
    EntityColor32 cVal = inputdata.m_Value.m_Color;
    if (m_LightColor != cVal.m_uRgba) {
        NetworkStateChanged(offsetof(CEnvProjectedTexture, m_LightColor), -1, ChangeAccessorFieldPathIndex_t());
        m_LightColor = cVal.m_uRgba;
    }
}

// server.dll:0x3c9280 (70 B, exact-refs)
void CEnvVolumetricFogControllerBoolOps::InputEnableIndirect(const EntityTypedInputData& inputdata) {
    bool bVal = inputdata.m_Value.m_bValue;
    if (m_bEnableIndirect != bVal) {
        NetworkStateChanged(offsetof(CEnvVolumetricFogController, m_bEnableIndirect), -1, ChangeAccessorFieldPathIndex_t());
        m_bEnableIndirect = bVal;
    }
}

// server.dll:0x8750d0 (67 B, exact-refs)
void CLightGlowColorOps::InputColor(const EntityTypedInputData& inputdata) {
    EntityColor32 cVal = inputdata.m_Value.m_Color;
    uint32_t& rColor = *reinterpret_cast<uint32_t*>(m_clrRender);
    if (rColor != cVal.m_uRgba) {
        NetworkStateChanged(offsetof(CBaseModelEntity, m_clrRender), -1, ChangeAccessorFieldPathIndex_t());
        rColor = cVal.m_uRgba;
    }
}
