#pragma once
// src: RTTI .?AVC_PathParticleRope@@; schema C_PathParticleRope (client.dll.json: sizeof 0x5e0, base C_BaseEntity 0x4d8);
//      str "InputStart" .. "InputDisablePin" (datadesc input table, client.dll:0x73ff60). Server class:
//      work/src/server.dll/include/CPathParticleRope.h.
#include "../../../include/source2/client_entities.h"
#include "../../../include/source2/particleslib_p15.h"
#include "../../../include/source2/resource_strong_handle.h"
#include "../../../include/source2/tier1/utlobjectreference.h"
#include "../../../include/source2/variant.h"

// src: client.dll:0x25bd40 (C_BaseEntity think scheduling: entity, next think time, context name; same as w156_client_point_camera.h)
void ClientSetNextThink(C_BaseEntity* pEntity, float flThinkTime, const char* pszContext);

// guess: names; the values are those the inputs store and UpdateEffect (client.dll:0x742920) switches on
enum PathParticleRopeEffectState_t {
    ROPE_EFFECT_SIMULATING = 1,
    ROPE_EFFECT_FROZEN = 2,
    ROPE_EFFECT_STOPPED = 3,
    ROPE_EFFECT_DESTROYED = 4,
    ROPE_EFFECT_ENDCAP = 5,
};

struct CEntityPrecacheContext; // src/server.dll/include/EntityPrecacheContext.h

class C_PathParticleRope : public C_BaseEntity {
public:
    void ClientThink() override; // client.dll:0x743430
    virtual const CStrongHandle<InfoForResourceTypeIParticleSystemDefinition>& GetEffectIndex(); // slot 205 (+0x668), client.dll:0x73ff40 guess: name

    void InputStart(inputdata_t& inputdata);      // client.dll:0x742470
    void InputStop(inputdata_t& inputdata);       // client.dll:0x742520
    void InputStopEndCap(inputdata_t& inputdata); // client.dll:0x742560
    void InputDestroy(inputdata_t& inputdata);    // client.dll:0x7425a0
    void InputDisablePin(inputdata_t& inputdata); // client.dll:0x7425e0
    void DisablePin(const char* pszNodeName);     // guess: name; client.dll:0x742730
    void UpdatePathNodes();                       // guess: name; client.dll:0x742a50
    void UpdateRadiusAndSlack();                  // guess: name; client.dll:0x7428d0
    void Precache(CEntityPrecacheContext* pContext); // vtable slot 5 (+0x28), client.dll:0x741370
    void UpdateEffect();                          // guess: name; client.dll:0x742920

    bool m_bStartActive;                          // +0x4d8
    float m_flMaxSimulationTime;                  // +0x4dc
    CUtlSymbolLarge m_iszEffectName;              // +0x4e0
    CUtlVector<CUtlSymbolLarge> m_PathNodes_Name; // +0x4e8
    float m_flParticleSpacing;                    // +0x500
    float m_flSlack;                              // +0x504
    float m_flRadius;                             // +0x508
    uint32_t m_ColorTint;                         // +0x50c
    int32_t m_nEffectState;                       // +0x510
    CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> m_iEffectIndex; // +0x518
    CUtlVector<Vector> m_PathNodes_Position;      // +0x520
    CUtlVector<Vector> m_PathNodes_TangentIn;     // +0x538
    CUtlVector<Vector> m_PathNodes_TangentOut;    // +0x550
    CUtlVector<Vector> m_PathNodes_Color;         // +0x568
    CUtlVector<bool> m_PathNodes_PinEnabled;      // +0x580
    CUtlVector<float> m_PathNodes_RadiusScale;    // +0x598
    float m_flStopTime;                           // +0x5b0 guess: name (server twin +0x518)
    bool m_bEffectCreated;                        // +0x5b4 guess: name
    CUtlReference<CNewParticleEffect> m_hEffect;  // +0x5b8 guess: name
};
static_assert(offsetof(C_PathParticleRope, m_nEffectState) == 0x510, "C_PathParticleRope::m_nEffectState");
static_assert(offsetof(C_PathParticleRope, m_PathNodes_PinEnabled) == 0x580, "C_PathParticleRope::m_PathNodes_PinEnabled");
static_assert(offsetof(C_PathParticleRope, m_flStopTime) == 0x5b0, "C_PathParticleRope::m_flStopTime");
static_assert(offsetof(C_PathParticleRope, m_hEffect) == 0x5b8, "C_PathParticleRope::m_hEffect");
