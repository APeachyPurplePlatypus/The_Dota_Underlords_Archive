#pragma once
// src: RTTI (.?AVCEnvBeam@@, .?AVCBeam@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CBeam 0x6d8 [24 fields], CEnvBeam 0x780 [19 fields], base CBaseModelEntity 0x638);
//      str (".vmat", "particles/beams/default_beam.vpcf",
//           "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n",
//           "Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!_V_strncpy, tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z,
//           tier0.dll!_V_SetExtension, tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CBeam / CEnvBeam header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "entity_io.h" // CEntityIOOutput
#include "networkvar_plain_member.h"
#include "resource_strong_handle.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) void _V_SetExtension(char* path, const char* extension, int pathBufferSize);
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch);

class IBeamResourceManifest {
public:
    virtual void Bm0(); virtual void Bm1();
    virtual void AddResource(const char* pszPath); // slot 2 (+0x10)
    virtual void Bm3(); virtual void Bm4();
    virtual bool IsPrecacheIgnored();              // slot 5 (+0x28)
};

struct CBeamPrecacheContext {
    uint64_t m_nContext00;                   // +0x00
    uint64_t m_nContext08;                   // +0x08
    IBeamResourceManifest* m_pManifest;      // +0x10
};
static_assert(offsetof(CBeamPrecacheContext, m_pManifest) == 0x10, "CBeamPrecacheContext::m_pManifest");

struct CBeamSpawnGroupFallback {
    uint64_t m_nState00;                     // +0x00
    IBeamResourceManifest* m_pDefaultManifest; // +0x08
};

extern CBeamSpawnGroupFallback* g_pBeamSpawnGroupFallback; // src: server.dll:0x12538a0

void Server_EntityInstancePrecache(CBaseEntity* pSelf, CBeamPrecacheContext* pCtx); // src: server.dll:0xb19690

// ---- CBeam (schema server.dll.json: sizeof 0x6d8, 24 fields, base CBaseModelEntity 0x638) ----
class CBeam : public CBaseModelEntity {
public:
    CBeam(); // server.dll:0x7f4170 (called by the inline CEnvBeam constructor in the schema class ops 0x82d9d0)
    // public Source SDK beam_shared.cpp: only the end position depends on the move parent and m_vecEndPos
    const Vector& GetAbsStartPos() const; // server.dll:0x7f4890
    const Vector& GetAbsEndPos() const;   // server.dll:0x7f4a00
    int ShouldTransmit(const CCheckTransmitInfo* pInfo) override; // slot 68, server.dll:0x7f5990 (202 B)
    virtual const char* GetDecalName(); // slot 215, the last of CBeam (server.dll:0x7f31f0); CEnvBeam has its own (0x829f10)
    void RelinkBeam();                  // server.dll:0x7f5120
    void BeamDamage(class CGameTrace* ptr); // server.dll:0x7f5280
    void BeamInitBounds();              // server.dll:0x7f4480 (guess: name; called by CBeam::Spawn)

    float GetWidth() const { return m_fWidth; }
    void SetWidth(float width);
    void SetEndWidth(float endWidth);

    float m_flFrameRate;            // +0x638
    float m_flHDRColorScale;        // +0x63c
    float m_flFireTime;             // +0x640
    float m_flDamage;               // +0x644
    int32_t m_nNumBeamEnts;         // +0x648
    uint32_t m_nNumBeamEntsRest;    // +0x64c
    uint64_t m_hBaseMaterial;       // +0x650
    int64_t m_nHaloIndex;           // +0x658
    int32_t m_nBeamType;            // +0x660
    int32_t m_nBeamFlags;           // +0x664
    CBaseHandle m_hAttachEntity[10];// +0x668
    uint8_t m_nAttachIndex[10];     // +0x690
    uint8_t m_nAttachIndexRest[2];  // +0x69a
    float m_fWidth;                 // +0x69c
    float m_fEndWidth;              // +0x6a0
    float m_fFadeLength;            // +0x6a4
    float m_fHaloScale;             // +0x6a8
    float m_fAmplitude;             // +0x6ac
    float m_fStartFrame;            // +0x6b0
    float m_fSpeed;                 // +0x6b4
    float m_flFrame;                // +0x6b8
    int32_t m_nClipStyle;           // +0x6bc
    bool m_bTurnedOff;              // +0x6c0
    Vector m_vecEndPos;             // +0x6c4
    CBaseHandle m_hEndEntity;       // +0x6d0
    int32_t m_nDissolveType;        // +0x6d4
};
static_assert(offsetof(CBeam, m_vecEndPos) == 0x6c4, "CBeam::m_vecEndPos");
static_assert(sizeof(CBeam) == 0x6d8, "CBeam size");

NETWORK_VAR_CHANGER(CBeam, m_fWidth)
NETWORK_VAR_CHANGER(CBeam, m_fEndWidth)

inline void CBeam::SetWidth(float width) {
    SetNetworkVar<CBeam_NetworkVar_m_fWidth>(m_fWidth, (width < 102.3f) ? width : 102.3f);
}

inline void CBeam::SetEndWidth(float endWidth) {
    SetNetworkVar<CBeam_NetworkVar_m_fEndWidth>(m_fEndWidth, (endWidth < 102.3f) ? endWidth : 102.3f);
}

// ---- CEnvBeam (schema server.dll.json: sizeof 0x780, 19 fields, base CBeam 0x6d8) ----
class CEnvBeam : public CBeam {
public:
    const char* GetDecalName() override; // slot 215, server.dll:0x829f10
    CSchemaClassBinding* Schema_DynamicBinding() override;                 // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops 0x82d9d0 (op 0)

    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x82abb0 (1418 B, chained)
    void MarkForTransmit(void* pInfo, bool bForce) override; // slot 69, server.dll:0x7f58b0
    void Precache(CBeamPrecacheContext* pCtx);      // server.dll:0x82b140 (316 B)
    void Activate(int nActivateType);               // server.dll:0x82b280 (272 B, slot 9)
    void BeamUpdateVars();                          // src: server.dll:0x82d330; guess: name (Source SDK CEnvBeam::Activate calls it here)
    void StrikeThink();                             // src: server.dll:0x82b710 (datamap)
    void UpdateThink();                             // src: server.dll:0x82c400 (datamap)

    // defaults = the stores of the inline constructor in the schema class ops server.dll:0x82d9d0
    int32_t m_active;                       // +0x6d8
    uint32_t m_nActiveRest;                 // +0x6dc
    CStrongHandle<InfoForResourceTypeIMaterial2> m_spriteTexture; // +0x6e0
    CUtlSymbolLarge m_iszStartEntity;       // +0x6e8
    CUtlSymbolLarge m_iszEndEntity;         // +0x6f0
    float m_life;                           // +0x6f8
    float m_boltWidth;                      // +0x6fc
    float m_noiseAmplitude;                 // +0x700
    int32_t m_speed;                        // +0x704
    float m_restrike;                       // +0x708
    uint32_t m_nRestrikeRest;               // +0x70c
    const char* m_iszSpriteName = nullptr;  // +0x710
    int32_t m_frameStart;                   // +0x718
    Vector m_vEndPointWorld;                // +0x71c
    Vector m_vEndPointRelative;             // +0x728
    float m_radius;                         // +0x734
    int32_t m_TouchType;                    // +0x738 (schema enum Touch_t, field 15)
    uint32_t m_nTouchTypeRest;              // +0x73c
    CUtlSymbolLarge m_iFilterName;          // +0x740
    CBaseHandle m_hFilter;                  // +0x748
    uint32_t m_nFilterRest;                 // +0x74c
    CUtlSymbolLarge m_iszDecal;             // +0x750
    CEntityIOOutput m_OnTouchedByEntity;    // +0x758
};
static_assert(offsetof(CEnvBeam, m_iszSpriteName) == 0x710, "CEnvBeam::m_iszSpriteName");
static_assert(offsetof(CEnvBeam, m_OnTouchedByEntity) == 0x758, "CEnvBeam::m_OnTouchedByEntity");
static_assert(sizeof(CEnvBeam) == 0x780, "CEnvBeam size");
