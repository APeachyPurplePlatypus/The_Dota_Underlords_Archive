#pragma once
// src: RTTI (.?AVCPointSpotlight@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPointSpotlight 0x6d8 [15 fields], base CModelPointEntity 0x638);
//      str ("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n",
//           "materials/sprites/light_glow03.vmat",
//           "materials/sprites/glow_test02.vmat");
//      imp (tier0.dll!Warning, tier0.dll!V_GetFileExtension);
//      reads server_model_point_entity.h read-only.
// Standalone Source 2 server CPointSpotlight header.

#include <stddef.h>
#include <stdint.h>

#include "server_model_point_entity.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern "C" __declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);

class ISpotlightResourceManifest {
public:
    virtual void Sm0();
    virtual void Sm1();
    virtual void AddResource(const char* pszPath); // slot 2 (+0x10)
};

class ISpotlightResourceSystem {
public:
    virtual void Sr0();

    ISpotlightResourceManifest* m_pDefaultManifest; // +0x08
};
static_assert(offsetof(ISpotlightResourceSystem, m_pDefaultManifest) == 0x08, "m_pDefaultManifest");

struct CPointSpotlightPrecacheContext {
    const char* m_pszEntityName;              // +0x00
    CEntityKeyValues* m_pKeyValues;           // +0x08
    ISpotlightResourceManifest* m_pManifest;  // +0x10
};
static_assert(offsetof(CPointSpotlightPrecacheContext, m_pManifest) == 0x10, "m_pManifest");

struct CPointSpotlightThinkToken {
    uint32_t m_nHashCode;
};
static_assert(sizeof(CPointSpotlightThinkToken) == 4, "CPointSpotlightThinkToken size");

extern ISpotlightResourceSystem* g_pSpotlightResourceSystem; // src: server.dll:0x12538a0

void Server_SpotlightBasePrecache(CEntityInstance* pSelf, CPointSpotlightPrecacheContext* pContext); // src: server.dll:0xb19690
void Server_SpotlightInitCollision(CCollisionProperty* pCol);                                        // src: server.dll:0x806810
void Server_SpotlightSetThink(CBaseEntity* pSelf, void (*pfnThink)(), float flNextThink, CPointSpotlightThinkToken nCtx, void* pCtx); // src: server.dll:0x3a5850

// ---- CPointSpotlight (schema server.dll.json: sizeof 0x6d8, 15 fields, base CModelPointEntity 0x638) ----
class CPointSpotlight : public CModelPointEntity {
public:
    void Precache(CPointSpotlightPrecacheContext* pContext); // server.dll:0x902610 (177 B)
    void Activate(int nActivateType) override; // slot 9; server.dll:0x9032f0 (119 B)
    void OnEntityEvent(int event, void* pEventData);         // server.dll:0x903370 (301 B, slot 109)
    // Names: public Source SDK 2013 game/server/point_spotlight.cpp (same bodies)
    void CreateEfficientSpotlight();                         // src: server.dll:0x902f50
    void SpotlightCreate();                                  // src: server.dll:0x9035a0
    Vector SpotlightCurrentPos();                            // src: server.dll:0x9045c0
    void ComputeRenderInfo();                                // src: server.dll:0x902a90
    void SpotlightThink();                                   // src: server.dll:0x9034d0
    void SpotlightUpdate();                                  // src: server.dll:0x9049a0
    void SpotlightDestroy();                                 // src: server.dll:0x904820

    bool m_bSpotlightOn;               // +0x638
    bool m_bEfficientSpotlight;        // +0x639
    Vector m_vSpotlightTargetPos;      // +0x63c
    Vector m_vSpotlightCurrentPos;     // +0x648
    Vector m_vSpotlightDir;            // +0x654
    int64_t m_nHaloSprite;             // +0x660
    CBaseHandle m_hSpotlight;          // +0x668
    CBaseHandle m_hSpotlightTarget;    // +0x66c
    float m_flSpotlightMaxLength;      // +0x670
    float m_flSpotlightCurLength;      // +0x674
    float m_flSpotlightGoalWidth;      // +0x678
    float m_flHaloScale;               // +0x67c
    uint64_t m_flHDRColorScale;        // +0x680
    CEntityOutput m_OnOn;              // +0x688
    CEntityOutput m_OnOff;             // +0x6b0
};
static_assert(offsetof(CPointSpotlight, m_bSpotlightOn) == 0x638, "CPointSpotlight::m_bSpotlightOn");
static_assert(offsetof(CPointSpotlight, m_bEfficientSpotlight) == 0x639, "CPointSpotlight::m_bEfficientSpotlight");
static_assert(offsetof(CPointSpotlight, m_OnOff) == 0x6b0, "CPointSpotlight::m_OnOff");
static_assert(sizeof(CPointSpotlight) == 0x6d8, "CPointSpotlight size");
