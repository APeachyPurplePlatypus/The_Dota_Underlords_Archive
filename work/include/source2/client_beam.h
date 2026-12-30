#pragma once
// src: RTTI (.?AVC_Beam@@, .?AVC_BaseModelEntity@@ in client.dll:0x7bbbc0, 0x7bd330, 0x7bd5d0)
//      schema (work/schemas/client.dll.json C_Beam sizeof 1960, 25 fields)
//      str ("particles/beams/default_beam.vpcf" @ client.dll:0xe68f18,
//           "Attempted to find unknown particle system \"%s\"\n" @ client.dll:0xe8d3b8)
// Canonical Source 2 C_Beam header (reads client_entities.h & client_point_hint_ui.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_beam_particle_property.h"
#include "client_entities.h"
#include "client_point_hint_ui.h"

class ISchemaSystemTypeScope;

extern void BaseEntity_SetNextClientThink(C_BaseEntity* pEnt, int32_t nMode, int32_t nContext); // src: client.dll:0x7cdb40

class IBeamGlowManager {
public:
    virtual void v00(); virtual void v01();
    virtual void UnregisterGlowObject(uint32_t hEntity); // slot 2 (+0x10)
};
extern IBeamGlowManager* g_pBeamGlowManager;           // src: client.dll:0x10ab850
extern void Beam_BaseUpdateOnRemove(C_BaseEntity* pEnt); // src: client.dll:0x7c56c0

class C_Beam : public C_BaseModelEntity {
public:
    C_Beam(); // called by ops 2 and 4 of the schema class ops client.dll:0x2994c0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    float m_flFrameRate;            // +0x6e8
    float m_flHDRColorScale;        // +0x6ec
    float m_flFireTime;             // +0x6f0
    float m_flDamage;               // +0x6f4
    uint8_t m_nNumBeamEnts;         // +0x6f8
    uint32_t m_queryHandleHalo;     // +0x6fc
    uint8_t m_OpaqueBeamParticles[0x10]; // +0x700..+0x710 // RULE-EXCEPTION: filler-member, schema span of m_pBeamParticle before the effect UpdateOnRemove stops
    CNewParticleEffect* m_pBeamEffect;   // +0x710 guess: name (client.dll:0x7bdcb6)
    void* m_pUnk718;                     // +0x718 guess: no reader found
    void* m_hBaseMaterial;          // +0x720
    void* m_nHaloIndex;             // +0x728
    int32_t m_nBeamType;            // +0x730
    uint32_t m_nBeamFlags;          // +0x734
    CBaseHandle m_hAttachEntity[10]; // +0x738..+0x760
    uint8_t m_nAttachIndex[10];     // +0x760..+0x76a
    float m_fWidth;                 // +0x76c
    float m_fEndWidth;              // +0x770
    float m_fFadeLength;            // +0x774
    float m_fHaloScale;             // +0x778
    float m_fAmplitude;             // +0x77c
    float m_fStartFrame;            // +0x780
    float m_fSpeed;                 // +0x784
    float m_flFrame;                // +0x788
    int32_t m_nClipStyle;           // +0x78c
    bool m_bTurnedOff;              // +0x790
    Vector m_vecEndPos;             // +0x794..+0x7a0
    CBaseHandle m_hEndEntity;       // +0x7a0
    int32_t m_nDissolveType;        // +0x7a4

    const Vector& GetStartPos();                 // src: client.dll:0x7bd970
    const Vector& GetEndPos();                   // src: client.dll:0x7bd880
    Vector WorldSpaceCenter();                   // src: client.dll:0x7bbbc0
    void UpdateOnRemove();                       // vtable slot 10: client.dll:0x7bdcb0
    void OnDataChanged(int32_t updateType);      // src: client.dll:0x7bd330
    void OnDataChanged(DataUpdateType_t updateType) override; // slot 86 (+0x2b0): client.dll:0x7bdf30
    void ComputeBounds(Vector& mins, Vector& maxs);           // src: client.dll:0x7be7a0 (public SDK name)
    void SetStartEntity(C_BaseEntity* pEntity);  // client.dll:0x7bd660 (public SDK name)
    void SetEndEntity(C_BaseEntity* pEntity);    // client.dll:0x7bd790 (public SDK name)
    void RelinkBeam();                           // src: client.dll:0x7bdad0 (public SDK name)
    void Precache(CHintPrecacheContext* pCtx);   // src: client.dll:0x7bd5d0
};
static_assert(offsetof(C_Beam, m_flFrameRate) == 0x6e8, "m_flFrameRate");
static_assert(offsetof(C_Beam, m_hAttachEntity) == 0x738, "m_hAttachEntity");
static_assert(offsetof(C_Beam, m_bTurnedOff) == 0x790, "m_bTurnedOff");
static_assert(offsetof(C_Beam, m_vecEndPos) == 0x794, "m_vecEndPos");
static_assert(sizeof(C_Beam) == 1960, "C_Beam size");
