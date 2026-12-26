#pragma once
// src: RTTI & datamap (CSoundEventEntity, CPointCommentaryNode, CDynamicLight, CTriggerBrush,
//                      CSoundOpvarSetPointEntity, CEnvPlayerSurfaceTrigger,
//                      CEnvVolumetricFogController, CFuncRotating input & think handlers in server.dll);
//      schema (work/schemas/server.dll.json: CDynamicLight 0x650 [9 fields],
//              CEnvPlayerSurfaceTrigger 0x4a0 [5 fields]);
//      reads frozen work/include/source2/ headers read-only.
// Standalone Source 2 server entity I/O & think handlers header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entity_input_ops.h"
#include "source2/server_sound_event_entity.h"
#include "source2/server_point_commentary.h"
#include "source2/server_trigger_brush.h"
#include "source2/server_sound_opvar_obb.h"
#include "source2/server_env_volumetric_fog_controller.h"
#include "source2/server_func_rotating.h"

namespace ServerEntityIOHandlersDetail {

struct NumericVariant {
    union {
        int32_t m_nInt;
        float m_flValue;
        double m_dValue;
        int64_t m_nRaw;
    };
    uint16_t m_nType;
    uint16_t m_nFlags;
};
static_assert(offsetof(NumericVariant, m_nType) == 0x08, "NumericVariant::m_nType");

struct NumericInputData {
    void* m_pActivator;
    void* m_pCaller;
    NumericVariant m_Value;
    int32_t m_nOutputID;
};
static_assert(offsetof(NumericInputData, m_Value) == 0x10, "NumericInputData::m_Value");

void TriggerBrushOnFlagsChanged(CBaseEntity* pSelf, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600
void SoundEventEntityRefreshSound(CBaseEntity* pSelf);                                       // src: server.dll:0x95c0d0
void ParseVariantAngle3(const CVariant* pVal, QAngle* pOut);                                 // src: server.dll:0x3c1fd0

} // namespace ServerEntityIOHandlersDetail

// ---- 1. CSoundEventEntityIOOps (inherits frozen CSoundEventEntity, ZERO new fields) ----
class CSoundEventEntityIOOps : public CSoundEventEntity {
public:
    void SoundFinishedThink();                     // server.dll:0x95c080 (80 B)
    void InputSetSoundName(inputdata_t& inputdata);// server.dll:0x95b1b0 (121 B)
};
static_assert(sizeof(CSoundEventEntityIOOps) == sizeof(CSoundEventEntity), "CSoundEventEntityIOOps size");

// ---- 2. CPointCommentaryNodeEnableOps (inherits frozen CPointCommentaryNode, ZERO new fields) ----
class CPointCommentaryNodeEnableOps : public CPointCommentaryNode {
public:
    void InputEnable(); // server.dll:0x810270 (87 B)
};
static_assert(sizeof(CPointCommentaryNodeEnableOps) == sizeof(CPointCommentaryNode), "CPointCommentaryNodeEnableOps size");

// ---- 3. CDynamicLightTurnOnOps (schema server.dll.json CDynamicLight: sizeof 0x650, 9 fields, base CBaseModelEntity 0x638) ----
class CDynamicLightTurnOnOps : public CBaseModelEntity {
public:
    void InputTurnOn(); // server.dll:0x818370 (89 B, exact-refs)

    uint8_t m_ActualFlags; // +0x638 (schema)
    uint8_t m_Flags;       // +0x639 (schema)
    uint8_t m_LightStyle;  // +0x63a (schema)
    bool m_On;             // +0x63b (schema)
    float m_Radius;        // +0x63c (schema)
    int32_t m_Exponent;    // +0x640 (schema)
    float m_InnerAngle;    // +0x644 (schema)
    float m_OuterAngle;    // +0x648 (schema)
    float m_SpotRadius;    // +0x64c (schema)
};
static_assert(offsetof(CDynamicLightTurnOnOps, m_Flags) == 0x639, "CDynamicLightTurnOnOps::m_Flags");
static_assert(offsetof(CDynamicLightTurnOnOps, m_On) == 0x63b, "CDynamicLightTurnOnOps::m_On");
static_assert(sizeof(CDynamicLightTurnOnOps) == 0x650, "CDynamicLightTurnOnOps size");

// ---- 4. CTriggerBrushToggleOps (inherits frozen CTriggerBrush, ZERO new fields) ----
class CTriggerBrushToggleOps : public CTriggerBrush {
public:
    void InputEnable();  // server.dll:0x895fc0 (97 B)
    void InputDisable(); // server.dll:0x896030 (97 B)
};
static_assert(sizeof(CTriggerBrushToggleOps) == sizeof(CTriggerBrush), "CTriggerBrushToggleOps size");

// ---- 5. CSoundOpvarSetPointInputOps (inherits frozen CSoundOpvarSetPointEntity, ZERO new fields) ----
class CSoundOpvarSetPointInputOps : public CSoundOpvarSetPointEntity {
public:
    void InputSetOpvarIndex(const ServerEntityIOHandlersDetail::NumericInputData& inputdata); // server.dll:0x94f800 (97 B, exact-refs)
};
static_assert(sizeof(CSoundOpvarSetPointInputOps) == sizeof(CSoundOpvarSetPointEntity), "CSoundOpvarSetPointInputOps size");

// ---- 6. CEnvPlayerSurfaceTriggerOps (schema server.dll.json CEnvPlayerSurfaceTrigger: sizeof 0x4a0, 5 fields, base CPointEntity 0x440) ----
class CEnvPlayerSurfaceTriggerOps : public CPointEntity {
public:
    void UpdateMaterialThink(); // server.dll:0x823c30 (102 B)

    int32_t m_iTargetGameMaterial;              // +0x440 (schema)
    int32_t m_iCurrentGameMaterial;             // +0x444 (schema)
    bool m_bDisabled;                           // +0x448 (schema)
    CEntityOutput m_OnSurfaceChangedToTarget;   // +0x450 (schema)
    CEntityOutput m_OnSurfaceChangedFromTarget; // +0x478 (schema)
};
static_assert(offsetof(CEnvPlayerSurfaceTriggerOps, m_OnSurfaceChangedToTarget) == 0x450, "m_OnSurfaceChangedToTarget");
static_assert(offsetof(CEnvPlayerSurfaceTriggerOps, m_OnSurfaceChangedFromTarget) == 0x478, "m_OnSurfaceChangedFromTarget");
static_assert(sizeof(CEnvPlayerSurfaceTriggerOps) == 0x4a0, "CEnvPlayerSurfaceTriggerOps size");

// ---- 7. CEnvVolumetricFogControllerRefreshOps (inherits frozen CEnvVolumetricFogController, ZERO new fields) ----
class CEnvVolumetricFogControllerRefreshOps : public CEnvVolumetricFogController {
public:
    void InputForceRefresh(); // server.dll:0x3c9230 (69 B, exact-refs)
};
static_assert(sizeof(CEnvVolumetricFogControllerRefreshOps) == sizeof(CEnvVolumetricFogController), "CEnvVolumetricFogControllerRefreshOps size");

// ---- 8. CFuncRotatingStartPosOps (inherits frozen CFuncRotating, ZERO new fields) ----
class CFuncRotatingStartPosOps : public CFuncRotating {
public:
    void InputSetStartPos(inputdata_t& inputdata); // server.dll:0x7f97e0 (71 B)
};
static_assert(sizeof(CFuncRotatingStartPosOps) == sizeof(CFuncRotating), "CFuncRotatingStartPosOps size");
