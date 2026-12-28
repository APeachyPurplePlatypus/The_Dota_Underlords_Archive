#pragma once
// src: RTTI (.?AVCClient_Precipitation@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json CClient_Precipitation, sizeof 1928, 11 fields)
// Canonical Source 2 CClient_Precipitation header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class ISchemaSystemTypeScope;

class CClientAlphaPropertyConcrete : public IClientAlphaProperty {
public:
    C_BaseEntity* m_pParent;   // +0x08
    uint8_t m_nRenderFX;
    uint8_t m_nRenderMode;
    uint8_t m_nFlags;
    uint8_t m_nRenderAlpha;
    uint16_t m_nEntityIndex; // src: guess - 16-bit setter at client.dll:0x8249e0
    alignas(4) uint16_t m_nFadeMinDist; // src: SetDistanceFade at client.dll:0x824a00
    uint16_t m_nFadeMaxDist;
    float m_flFadeScale;
    float m_flRenderFXStartTime;
    float m_flRenderFXDuration;

    void SetRenderFX(uint8_t nRenderFX, uint8_t nRenderMode, float flStartTime, float flDuration) override;
};
static_assert(offsetof(CClientAlphaPropertyConcrete, m_flRenderFXStartTime) == 0x20, "RenderFX start time");
static_assert(offsetof(CClientAlphaPropertyConcrete, m_nRenderAlpha) == 0x13, "CClientAlphaPropertyConcrete::m_nRenderAlpha");

struct CPrecipitationThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CPrecipitationThinkList g_PrecipitationThinkList; // src: client.dll:0x10bda30

extern void Precipitation_EntityInstanceSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540
extern void Precipitation_BaseOnPostData(C_BaseModelEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x5ff350
extern void Precipitation_BaseOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0
extern void Precipitation_ClientThinkThunk();                                         // src: client.dll:0x08fbfc

class CClient_Precipitation : public C_BaseModelEntity {
public:
    CClient_Precipitation(); // called by ops 2 and 4 of the schema class ops client.dll:0x303d60
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    int32_t m_nPrecipType;                              // +0x06e8 (1768)
    float m_flDensity;                                  // +0x06ec (1772)
    uint8_t m_Opaque6F0[8];                             // +0x06f0..+0x06f8 // RULE-EXCEPTION: filler-member, opaque precipitation density span before m_flParticleInnerDist (+0x6f8)
    float m_flParticleInnerDist;                        // +0x06f8 (1784)
    uint32_t m_nAlign6FC;                               // +0x06fc
    void* m_pParticleInnerNearDef;                      // +0x0700 (1792)
    void* m_pParticleInnerFarDef;                       // +0x0708 (1800)
    void* m_pParticleOuterDef;                          // +0x0710 (1808)
    uint8_t m_Opaque718[0x60];                          // +0x0718..+0x0778 // RULE-EXCEPTION: filler-member, opaque precipitation particle emitters before m_tParticlePrecipTraceTimer (+0x778)
    uint64_t m_tParticlePrecipTraceTimer;               // +0x0778 (1912)
    bool m_bActiveParticlePrecipEmitter;                // +0x0780 (1920)
    bool m_bParticlePrecipInitialized;                  // +0x0781 (1921)
    bool m_bHasSimulatedSinceLastSceneObjectUpdate;     // +0x0782 (1922)
    uint8_t m_nAlign783;                                // +0x0783
    int32_t m_nAvailableSheetSequencesMaxIndex;         // +0x0784 (1924)

    void DispatchSpawn(CEntityKeyValues* pKV);          // src: guess - client.dll:0x27d180
    void OnDataChanged(int32_t nUpdateType);            // src: client.dll:0x8bd9b0
    void OnPostData(int32_t nUpdateType);            // src: client.dll:0x8bdad0
};
static_assert(offsetof(CClient_Precipitation, m_nPrecipType) == 0x6e8, "CClient_Precipitation::m_nPrecipType");
static_assert(offsetof(CClient_Precipitation, m_flDensity) == 0x6ec, "CClient_Precipitation::m_flDensity");
static_assert(offsetof(CClient_Precipitation, m_flParticleInnerDist) == 0x6f8, "CClient_Precipitation::m_flParticleInnerDist");
static_assert(offsetof(CClient_Precipitation, m_pParticleOuterDef) == 0x710, "CClient_Precipitation::m_pParticleOuterDef");
static_assert(offsetof(CClient_Precipitation, m_tParticlePrecipTraceTimer) == 0x778, "CClient_Precipitation::m_tParticlePrecipTraceTimer");
static_assert(offsetof(CClient_Precipitation, m_nAvailableSheetSequencesMaxIndex) == 0x784, "CClient_Precipitation::m_nAvailableSheetSequencesMaxIndex");
static_assert(sizeof(CClient_Precipitation) == 1928, "CClient_Precipitation size");
