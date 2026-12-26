#pragma once
// src: RTTI CPathParticleRope; schema CPathParticleRope (server.dll.json: sizeof 0x520, base CBaseEntity 0x440);
//      str "InputStop"/"Stop", "InputStopEndCap"/"StopPlayEndCap", "InputDestroy"/"DestroyImmediately" (datadesc, server.dll:0x763eeb)
// Fields up to m_nEffectState; m_nEffectState is a networked variable (networkvar.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "networkvar.h"

bool FUN_00b19590(CBaseEntity* pEnt); // src: server.dll:0xb19590 (entity-state gate the rope inputs check first; name unknown)

struct CEntityPrecacheContext; // src/server.dll/include/EntityPrecacheContext.h

class CPathParticleRope : public CBaseEntity {
public:
    typedef CPathParticleRope ThisClass;

    void InputStop(inputdata_t& inputdata);       // src: str "InputStop"
    void InputStopEndCap(inputdata_t& inputdata); // src: str "InputStopEndCap"
    void InputDestroy(inputdata_t& inputdata);    // src: str "InputDestroy"
    void InputDisablePin(inputdata_t& inputdata); // src: str "InputDisablePin" / "DisablePin"; server.dll:0x7668b0
    void Think();                                 // vtable slot 123 (+0x3d8), server.dll:0x766660
    void Precache(CEntityPrecacheContext* pContext); // vtable slot 5 (+0x28), server.dll:0x7652b0
    void DisablePin(const char* pszNodeName);     // guess: name; server.dll:0x7669e0, clears m_PathNodes_PinEnabled of the named nodes

    bool m_bStartActive;                          // src: schema +0x440
    float m_flMaxSimulationTime;                  // src: schema +0x444
    CUtlSymbolLarge m_iszEffectName;              // src: schema +0x448
    CUtlVector<CUtlSymbolLarge> m_PathNodes_Name; // src: schema +0x450
    float m_flParticleSpacing;                    // src: schema +0x468
    float m_flSlack;                              // src: schema +0x46c
    float m_flRadius;                             // src: schema +0x470
    Color m_ColorTint;                            // src: schema +0x474
    CNetworkVar(int32_t, m_nEffectState);         // src: schema +0x478
    void* m_iEffectIndex;                         // src: schema +0x480; guess: a resource handle (8 bytes, 8-byte aligned)
    CUtlVector<Vector> m_PathNodes_Position;      // src: schema +0x488
    CUtlVector<Vector> m_PathNodes_TangentIn;     // src: schema +0x4a0
    CUtlVector<Vector> m_PathNodes_TangentOut;    // src: schema +0x4b8
    CUtlVector<Vector> m_PathNodes_Color;         // src: schema +0x4d0
    CUtlVector<bool> m_PathNodes_PinEnabled;      // src: schema +0x4e8
    CUtlVector<float> m_PathNodes_RadiusScale;    // src: schema +0x500
    float m_flStopTime;                           // +0x518 guess: name; Think changes the effect state once this time has passed
};
static_assert(offsetof(CPathParticleRope, m_iszEffectName) == 0x448, "m_iszEffectName");
static_assert(offsetof(CPathParticleRope, m_flRadius) == 0x470, "m_flRadius");
static_assert(offsetof(CPathParticleRope, m_nEffectState) == 0x478, "m_nEffectState");
static_assert(offsetof(CPathParticleRope, m_PathNodes_PinEnabled) == 0x4e8, "m_PathNodes_PinEnabled");
static_assert(offsetof(CPathParticleRope, m_flStopTime) == 0x518, "m_flStopTime");
static_assert(sizeof(CPathParticleRope) == 0x520, "CPathParticleRope size");
