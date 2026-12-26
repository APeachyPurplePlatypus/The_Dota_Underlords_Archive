#pragma once
// src: RTTI & datamap (CFogController, CFuncOccluder, CPointCommentaryNode, CCommentaryAuto,
//                      CFuncTimescale, CDynamicLight, CTargetChangeGravity, CInventoryManager in server.dll);
//      schema (work/schemas/server.dll.json: CFogController 0x4a8 [3 fields], CFuncOccluder 0x640 [1 field],
//              CFuncTimescale 0x458 [5 fields], CCommentaryAuto 0x4b8 [3 fields],
//              CDynamicLight 0x650 [9 fields], CTargetChangeGravity 0x448 [2 fields]);
//      reads frozen work/include/source2/ headers read-only.
// Standalone Source 2 server fog, occluder, commentary, timescale, light & inventory operations header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_point_commentary.h"
#include "source2/dac_inventory.h"

namespace ServerEntityFogNavDetail {

struct FogColor32 {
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
static_assert(sizeof(FogColor32) == 4, "FogColor32 size");

struct FogColorVariant {
    union {
        FogColor32 m_Color;
        int64_t m_nRaw;
    };
    uint16_t m_nType;
    uint16_t m_nFlags;
};
static_assert(offsetof(FogColorVariant, m_nType) == 0x08, "FogColorVariant::m_nType");

struct FogColorInputData {
    void* m_pActivator;
    void* m_pCaller;
    FogColorVariant m_Value;
    int32_t m_nOutputID;
};
static_assert(offsetof(FogColorInputData, m_Value) == 0x10, "FogColorInputData::m_Value");

class CGameTimescaleSystem {
public:
    void SetDesiredTimescale(float flDesired, float flAccel, float flMinBlend, float flBlendMult); // src: server.dll:0x8467c0
    void ResetTimescale();                                                                        // src: server.dll:0x846580
};
extern CGameTimescaleSystem g_ServerGameTimescale; // src: server.dll:0x11f8908

// Authentic fogparams_t matching frozen server_entities.h CServerFogParams (0x60 B)
// with virtual NetworkStateChanged at slot 0.
class CFogParamsNet {
public:
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 0 (+0x00)

    Vector dirPrimary;             // +0x08
    uint32_t colorPrimary;         // +0x14
    uint32_t colorSecondary;       // +0x18
    uint32_t colorPrimaryLerpTo;   // +0x1c
    uint32_t colorSecondaryLerpTo; // +0x20
    float start;                   // +0x24
    float end;                     // +0x28
    float farz;                    // +0x2c
    float maxdensity;              // +0x30
    float exponent;                // +0x34
    float HDRColorScale;           // +0x38
    float skyboxFogFactor;         // +0x3c
    float skyboxFogFactorLerpTo;   // +0x40
    float startLerpTo;             // +0x44
    float endLerpTo;               // +0x48
    float maxdensityLerpTo;        // +0x4c
    float lerptime;                // +0x50
    float duration;                // +0x54
    bool enable;                   // +0x58
    bool blend;                    // +0x59
    bool m_bNoReflectionFog;       // +0x5a (natural 8-byte alignment rounds sizeof to 0x60)
};
static_assert(offsetof(CFogParamsNet, colorPrimary) == 0x14, "CFogParamsNet::colorPrimary");
static_assert(offsetof(CFogParamsNet, colorSecondaryLerpTo) == 0x20, "CFogParamsNet::colorSecondaryLerpTo");
static_assert(sizeof(CFogParamsNet) == 0x60, "CFogParamsNet size");

} // namespace ServerEntityFogNavDetail

// ---- 1. CFogControllerColorOps (schema server.dll.json CFogController: sizeof 0x4a8, 3 fields, base CBaseEntity 0x440) ----
class CFogControllerColorOps : public CBaseEntity {
public:
    void InputSetColor(const ServerEntityFogNavDetail::FogColorInputData& inputdata);                // server.dll:0x3ca630 (68 B, exact-refs)
    void InputSetColorSecondary(const ServerEntityFogNavDetail::FogColorInputData& inputdata);       // server.dll:0x3ca680 (68 B, exact-refs)
    void InputSetColorLerpTo(const ServerEntityFogNavDetail::FogColorInputData& inputdata);          // server.dll:0x3cad10 (75 B, exact-refs)
    void InputSetColorSecondaryLerpTo(const ServerEntityFogNavDetail::FogColorInputData& inputdata); // server.dll:0x3cad60 (75 B, exact-refs)

    ServerEntityFogNavDetail::CFogParamsNet m_fog; // +0x440 (schema)
    bool m_bUseAngles;                             // +0x4a0 (schema)
    int32_t m_iChangedVariables;                   // +0x4a4 (schema)
};
static_assert(offsetof(CFogControllerColorOps, m_fog) == 0x440, "CFogControllerColorOps::m_fog");
static_assert(offsetof(CFogControllerColorOps, m_iChangedVariables) == 0x4a4, "CFogControllerColorOps::m_iChangedVariables");
static_assert(sizeof(CFogControllerColorOps) == 0x4a8, "CFogControllerColorOps size");

// ---- 2. CFuncOccluderOps (schema server.dll.json CFuncOccluder: sizeof 0x640, 1 field, base CBaseModelEntity 0x638) ----
class CFuncOccluderOps : public CBaseModelEntity {
public:
    void InputEnable();  // server.dll:0x7078b0 (80 B)
    void InputDisable(); // server.dll:0x707900 (73 B)

    bool m_bStartDisabled; // +0x638 (schema)
};
static_assert(offsetof(CFuncOccluderOps, m_bStartDisabled) == 0x638, "CFuncOccluderOps::m_bStartDisabled");
static_assert(sizeof(CFuncOccluderOps) == 0x640, "CFuncOccluderOps size");

// ---- 3. CPointCommentaryNodeDisableOps (inherits frozen CPointCommentaryNode, ZERO new fields) ----
class CPointCommentaryNodeDisableOps : public CPointCommentaryNode {
public:
    void InputDisable(); // server.dll:0x8102d0 (80 B)
};
static_assert(sizeof(CPointCommentaryNodeDisableOps) == sizeof(CPointCommentaryNode), "CPointCommentaryNodeDisableOps size");

// ---- 4. CCommentaryAutoOps (schema server.dll.json CCommentaryAuto: sizeof 0x4b8, 3 fields, base CBaseEntity 0x440) ----
class CCommentaryAutoOps : public CBaseEntity {
public:
    void InputMultiplayerSpawned(); // server.dll:0x810790 (79 B)

    CEntityOutput m_OnCommentaryNewGame;          // +0x440 (schema)
    CEntityOutput m_OnCommentaryMidGame;          // +0x468 (schema)
    CEntityOutput m_OnCommentaryMultiplayerSpawn; // +0x490 (schema)
};
static_assert(offsetof(CCommentaryAutoOps, m_OnCommentaryMultiplayerSpawn) == 0x490, "m_OnCommentaryMultiplayerSpawn");
static_assert(sizeof(CCommentaryAutoOps) == 0x4b8, "CCommentaryAutoOps size");

// ---- 5. CFuncTimescaleOps (schema server.dll.json CFuncTimescale: sizeof 0x458, 5 fields, base CBaseEntity 0x440) ----
class CFuncTimescaleOps : public CBaseEntity {
public:
    void InputStart(); // server.dll:0x846050 (81 B)
    void InputStop();  // server.dll:0x8460b0 (81 B)
    void InputReset(); // server.dll:0x846110 (43 B)

    float m_flDesiredTimescale;     // +0x440 (schema)
    float m_flAcceleration;         // +0x444 (schema)
    float m_flMinBlendRate;         // +0x448 (schema)
    float m_flBlendDeltaMultiplier; // +0x44c (schema)
    bool m_isStarted;               // +0x450 (schema)
};
static_assert(offsetof(CFuncTimescaleOps, m_isStarted) == 0x450, "CFuncTimescaleOps::m_isStarted");
static_assert(sizeof(CFuncTimescaleOps) == 0x458, "CFuncTimescaleOps size");

// ---- 6. CDynamicLightOps (schema server.dll.json CDynamicLight: sizeof 0x650, 9 fields, base CBaseModelEntity 0x638) ----
class CDynamicLightOps : public CBaseModelEntity {
public:
    void InputTurnOff(); // server.dll:0x8183d0 (77 B, exact-refs)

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
static_assert(offsetof(CDynamicLightOps, m_Flags) == 0x639, "CDynamicLightOps::m_Flags");
static_assert(offsetof(CDynamicLightOps, m_On) == 0x63b, "CDynamicLightOps::m_On");
static_assert(sizeof(CDynamicLightOps) == 0x650, "CDynamicLightOps size");

// ---- 7. CTargetChangeGravityOps (schema server.dll.json CTargetChangeGravity: sizeof 0x448, 2 fields, base CPointEntity 0x440) ----
class CTargetChangeGravityOps : public CPointEntity {
public:
    void InputResetGrav(inputdata_t& inputdata); // server.dll:0x811370 (67 B, exact-refs)

    int32_t m_iGravity; // +0x440 (schema)
    int32_t m_iOldGrav; // +0x444 (schema)
};
static_assert(offsetof(CTargetChangeGravityOps, m_iOldGrav) == 0x444, "CTargetChangeGravityOps::m_iOldGrav");
static_assert(sizeof(CTargetChangeGravityOps) == 0x448, "CTargetChangeGravityOps size");

// ---- 8. CServerInventoryManagerOps (inherits frozen IGameSystem, reuses CPlayerInventory of dac_inventory.h) ----
class CServerInventoryManagerOps : public IGameSystem {
public:
    void GameInit(const EventGameInit_t& msg) override;                                       // slot 3: server.dll:0x99af00
    void GameShutdown(const EventGameShutdown_t& msg) override;                                   // slot 4: server.dll:0x99afc0
    CPlayerInventory* GetInventoryForAccount(uint32_t unAccountID); // server.dll:0x99ae20 (98 B, exact-refs)

    CUtlVector<CPlayerInventory*> m_vecInventories;    // +0x10
};
static_assert(offsetof(CServerInventoryManagerOps, m_vecInventories) == 0x10, "CServerInventoryManagerOps::m_vecInventories");
