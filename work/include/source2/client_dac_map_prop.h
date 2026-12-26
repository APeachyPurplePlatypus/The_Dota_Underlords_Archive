#pragma once
// src: RTTI (.?AVC_DACMapProp@@, .?AVC_DynamicProp@@ in client.dll)
//      schema (work/schemas/client.dll.json C_DACMapProp, sizeof 3016, 2 fields)
// Canonical Source 2 C_DACMapProp header (reads client_props.h, client_dac_worldparticles.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_props.h"
#include "client_dac_worldparticles.h"

class C_DACMapProp;

struct CDacMapPropString {
    char* m_pString; // +0x00

    void Set(const char* pszValue); // src: client.dll:0xbf6550
};
static_assert(sizeof(CDacMapPropString) == 0x08, "CDacMapPropString size");

struct CDacMapPropRegistry {
    void Add(C_DACMapProp* pProp);    // src: client.dll:0x66a8c0
    void Remove(C_DACMapProp* pProp); // src: client.dll:0x66aa10
};

struct CDacMapPropThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CDacMapPropRegistry g_DacMapProps;       // src: client.dll:0x1159bd0
extern CDacMapPropThinkList g_DacMapPropThinks; // src: client.dll:0x10bda30

extern void DacMapProp_DynamicPropSpawn(C_DynamicProp* pProp);       // src: client.dll:0x6e3cb0
extern void DacMapProp_DynamicPropClientThink(C_DynamicProp* pProp); // src: client.dll:0x6e4ac0
extern void DacMapProp_StopParticle(CDacWpParticleList* pEffect, bool bA, bool bB, bool bC, bool bD); // src: client.dll:0xbc6750
extern void DacMapProp_ClientThinkThunk();                           // src: client.dll:0x08fbfc

// The definition of the prop, only the member read here. guess: names
struct DACMapPropDef_t {
    uint8_t m_Opaque00[0x224]; // RULE-EXCEPTION: filler-member, not read here
    float m_flActivationDelay; // +0x224 (0x61e81d) guess: seconds between two activations
};
static_assert(offsetof(DACMapPropDef_t, m_flActivationDelay) == 0x224, "DACMapPropDef_t::m_flActivationDelay");

class C_DACMapProp : public C_DynamicProp {
public:
    const DACMapPropDef_t* m_pPropDef; // +0x0b18 guess: name (0x61e80f)
    uint8_t m_OpaqueB20[0x18];       // +0x0b20..+0x0b38 // RULE-EXCEPTION: filler-member, opaque C_DACMapProp state before effect name (+0xb38)
    CDacMapPropString m_sEffectName; // +0x0b38
    CDacWpParticleLink m_hParticleA; // +0x0b40..+0x0b60
    CDacWpParticleLink m_hParticleB; // +0x0b60..+0x0b80
    uint64_t m_nReservedB80;         // +0x0b80
    uint8_t m_nStyleState;           // +0x0b88
    uint8_t m_OpaqueB89[0x17];       // +0x0b89..+0x0ba0 // RULE-EXCEPTION: filler-member, opaque C_DACMapProp runtime fields before m_nPropSize (+0xba0)
    int32_t m_nPropSize;             // +0x0ba0 (2976)
    uint8_t m_nPropSlot;             // +0x0ba4 one byte (schema type of another size than m_nPropSize; read at 0x61e931)
    int32_t m_nThinkState;           // +0x0ba8
    int32_t m_nPropState;            // +0x0bac
    float m_flStateChangeTime;       // +0x0bb0 guess: name; compared with Plat_FloatTime (0x61e83f)
    uint8_t m_OpaqueBB4[0x14];       // +0x0bb4..+0x0bc8 // RULE-EXCEPTION: filler-member, opaque C_DACMapProp tail fields (+0xbb4..+0xbc8)

    // src: client.dll:0x61e7f0 guess: names; the players' click on the prop, also sent to the server for the players who watch
    void Activate(bool bSendToServer, uint32_t nActivation);
    void PlayActivation(uint32_t nActivation); // src: client.dll:0x61e3e0 guess: name

    void ApplyStyle(uint8_t nStyle); // src: client.dll:0x61cbc0
    void UpdatePropState();          // src: client.dll:0x61cff0

    void OnPropSpawn();        // src: client.dll:0x61cb40
    void UpdateOnRemove();     // src: client.dll:0x61cee0
    void UpdateThinkSchedule();// src: client.dll:0x61e9f0
    void ClientThink();        // src: client.dll:0x61ea90
};
static_assert(offsetof(C_DACMapProp, m_sEffectName) == 0xb38, "C_DACMapProp::m_sEffectName");
static_assert(offsetof(C_DACMapProp, m_hParticleA) == 0xb40, "C_DACMapProp::m_hParticleA");
static_assert(offsetof(C_DACMapProp, m_hParticleB) == 0xb60, "C_DACMapProp::m_hParticleB");
static_assert(offsetof(C_DACMapProp, m_nPropSize) == 0xba0, "C_DACMapProp::m_nPropSize");
static_assert(offsetof(C_DACMapProp, m_nPropSlot) == 0xba4, "C_DACMapProp::m_nPropSlot");
static_assert(sizeof(C_DACMapProp) == 3016, "C_DACMapProp size");
