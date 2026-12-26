#pragma once
// src: RTTI & datamap (CBaseEntity::InputFireUser1..4, CLogicMeasureMovement,
//                      CPointWorldText, CFuncNavBlocker, CPointClientUIWorldTextPanel,
//                      CLogicGameEventListener, CEnvProjectedTexture,
//                      CEnvVolumetricFogController, CLightGlow input handlers in server.dll);
//      schema (work/schemas/server.dll.json: CLogicMeasureMovement 0x470 [9 fields],
//              CPointWorldText 0x898, CFuncNavBlocker 0x648, CLogicGameEventListener 0x490,
//              CEnvProjectedTexture 0x7a0, CEnvVolumetricFogController 0x4c0, CLightGlow 0x658);
//      reads frozen work/include/source2/ headers read-only.
// Standalone Source 2 server entity user-output, measure-movement, toggle, bool & color input handlers header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entity_input_ops.h"
#include "source2/server_entity_world_leaves.h"
#include "source2/server_entity_lifecycle_rebinds.h"
#include "source2/server_logic_game_event_listener.h"
#include "source2/server_env_projected_texture.h"
#include "source2/server_env_volumetric_fog_controller.h"
#include "source2/server_light_glow.h"

namespace ServerEntityUserInputsDetail {

struct EntityColor32 {
    union {
        struct {
            uint8_t r;
            uint8_t g;
            uint8_t b;
            uint8_t a;
        };
        uint32_t m_uRgba;
    };
};
static_assert(sizeof(EntityColor32) == 4, "EntityColor32 size");

struct EntityInputVariant {
    union {
        bool m_bValue;
        EntityColor32 m_Color;
        int64_t m_nRaw;
    };
    uint16_t m_nType;
    uint16_t m_nFlags;
};
static_assert(offsetof(EntityInputVariant, m_nType) == 0x08, "EntityInputVariant::m_nType");

struct EntityTypedInputData {
    void* m_pActivator;
    void* m_pCaller;
    EntityInputVariant m_Value;
    int32_t m_nOutputID;
};
static_assert(offsetof(EntityTypedInputData, m_Value) == 0x10, "EntityTypedInputData::m_Value");

struct PooledSymbolRet : public CUtlSymbolLarge {
    PooledSymbolRet() {}
};
static_assert(sizeof(PooledSymbolRet) == sizeof(CUtlSymbolLarge), "PooledSymbolRet size");

PooledSymbolRet AllocMeasurePooledString(const char* pszValue);                  // src: server.dll:0xb299e0
void MeasureMovementSetMeasureReference(CBaseEntity* pSelf, const char* pszName);// src: server.dll:0x878590
void MeasureMovementSetTarget(CBaseEntity* pSelf, const char* pszName);          // src: server.dll:0x8786a0
void MeasureMovementSetTargetReference(CBaseEntity* pSelf, const char* pszName); // src: server.dll:0x8787b0

} // namespace ServerEntityUserInputsDetail

// ---- 1. CBaseEntityUserInputOps (inherits frozen CBaseEntity in server_entities.h) ----
class CBaseEntityUserInputOps : public CBaseEntity {
public:
    void InputFireUser1(inputdata_t& inputdata); // server.dll:0x7dd5b0 (80 B)
    void InputFireUser2(inputdata_t& inputdata); // server.dll:0x7dd600 (80 B)
    void InputFireUser3(inputdata_t& inputdata); // server.dll:0x7dd650 (80 B)
    void InputFireUser4(inputdata_t& inputdata); // server.dll:0x7dd6a0 (80 B)
};
static_assert(sizeof(CBaseEntityUserInputOps) == sizeof(CBaseEntity), "CBaseEntityUserInputOps size");

// ---- 2. CLogicMeasureMovementInputOps (schema server.dll.json CLogicMeasureMovement: sizeof 0x470, 9 fields, base CLogicalEntity 0x440) ----
class CLogicMeasureMovementInputOps : public CLogicalEntity {
public:
    void InputSetMeasureReference(inputdata_t& inputdata); // server.dll:0x878fb0 (200 B)
    void InputSetTarget(inputdata_t& inputdata);           // server.dll:0x879080 (200 B)
    void InputSetTargetReference(inputdata_t& inputdata);  // server.dll:0x879150 (200 B)

    CUtlSymbolLarge m_strMeasureTarget;    // +0x440 (schema)
    CUtlSymbolLarge m_strMeasureReference; // +0x448 (schema)
    CUtlSymbolLarge m_strTargetReference;  // +0x450 (schema)
    CBaseHandle m_hMeasureTarget;          // +0x458 (schema)
    CBaseHandle m_hMeasureReference;       // +0x45c (schema)
    CBaseHandle m_hTarget;                 // +0x460 (schema)
    CBaseHandle m_hTargetReference;        // +0x464 (schema)
    float m_flScale;                       // +0x468 (schema)
    int32_t m_nMeasureType;                // +0x46c (schema)
};
static_assert(offsetof(CLogicMeasureMovementInputOps, m_strMeasureReference) == 0x448, "m_strMeasureReference");
static_assert(offsetof(CLogicMeasureMovementInputOps, m_strTargetReference) == 0x450, "m_strTargetReference");
static_assert(sizeof(CLogicMeasureMovementInputOps) == 0x470, "CLogicMeasureMovementInputOps size");

// ---- 3. Derived-entity InputToggle handlers (inherits frozen headers, ZERO new fields) ----
class CPointWorldTextToggleOps : public CPointWorldText {
public:
    void InputToggle(); // server.dll:0x911490 (75 B, exact-refs)
};
static_assert(sizeof(CPointWorldTextToggleOps) == sizeof(CPointWorldText), "CPointWorldTextToggleOps size");

class CFuncNavBlockerToggleOps : public CFuncNavBlockerOpsBase {
public:
    void InputToggle(); // server.dll:0x0a0210 (75 B, exact-refs; ICF-shared with CPointClientUIWorldTextPanel::InputToggle)
};
static_assert(sizeof(CFuncNavBlockerToggleOps) == sizeof(CFuncNavBlockerOpsBase), "CFuncNavBlockerToggleOps size");

class CLogicGameEventListenerToggleOps : public CLogicGameEventListener {
public:
    void InputToggle(); // server.dll:0x877880 (75 B, exact-refs)
};
static_assert(sizeof(CLogicGameEventListenerToggleOps) == sizeof(CLogicGameEventListener), "CLogicGameEventListenerToggleOps size");

// ---- 4. CEnvProjectedTextureBoolOps (inherits frozen CEnvProjectedTexture, ZERO new fields) ----
class CEnvProjectedTextureBoolOps : public CEnvProjectedTexture {
public:
    void InputSetCameraSpace(const ServerEntityUserInputsDetail::EntityTypedInputData& inputdata);    // server.dll:0x825c60 (70 B, exact-refs)
    void InputSetLightOnlyTarget(const ServerEntityUserInputsDetail::EntityTypedInputData& inputdata);// server.dll:0x825cb0 (70 B, exact-refs)
    void InputSetLightWorld(const ServerEntityUserInputsDetail::EntityTypedInputData& inputdata);     // server.dll:0x825d00 (70 B, exact-refs)
    void InputEnableShadows(const ServerEntityUserInputsDetail::EntityTypedInputData& inputdata);     // server.dll:0x825d50 (70 B, exact-refs)
    void InputSetLightColor(const ServerEntityUserInputsDetail::EntityTypedInputData& inputdata);     // server.dll:0x825da0 (67 B, exact-refs)
};
static_assert(sizeof(CEnvProjectedTextureBoolOps) == sizeof(CEnvProjectedTexture), "CEnvProjectedTextureBoolOps size");

// ---- 5. CEnvVolumetricFogControllerBoolOps (inherits frozen CEnvVolumetricFogController, ZERO new fields) ----
class CEnvVolumetricFogControllerBoolOps : public CEnvVolumetricFogController {
public:
    void InputEnableIndirect(const ServerEntityUserInputsDetail::EntityTypedInputData& inputdata); // server.dll:0x3c9280 (70 B, exact-refs)
};
static_assert(sizeof(CEnvVolumetricFogControllerBoolOps) == sizeof(CEnvVolumetricFogController), "CEnvVolumetricFogControllerBoolOps size");

// ---- 6. CLightGlowColorOps (inherits frozen CLightGlow, ZERO new fields) ----
class CLightGlowColorOps : public CLightGlow {
public:
    void InputColor(const ServerEntityUserInputsDetail::EntityTypedInputData& inputdata); // server.dll:0x8750d0 (67 B, exact-refs)
};
static_assert(sizeof(CLightGlowColorOps) == sizeof(CLightGlow), "CLightGlowColorOps size");
