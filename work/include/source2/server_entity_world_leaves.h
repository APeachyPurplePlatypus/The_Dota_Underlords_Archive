#pragma once
// src: RTTI (.?AVCBaseEntity@@, .?AVCPointWorldText@@, .?AVCCredits@@,
//            .?AVCPointPlayerMoveConstraint@@, .?AVCLogicCollisionPair@@, .?AVCWorld@@ in server.dll);
//      schema (work/schemas/server.dll.json: CPointWorldText 0x898, CCredits 0x470,
//              CPointPlayerMoveConstraint 0x490, CLogicCollisionPair 0x458);
//      imp (tier0.dll!V_stricmp_fast);
//      reads frozen server_model_point_entity.h and server_world.h read-only.
// Standalone Source 2 server entity & world leaf operations header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_model_point_entity.h"
#include "source2/server_world.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
}

struct inputdata_t; // source2/variant.h

namespace ServerEntityWorldDetail {

extern CWorld* g_pWorldEntity; // src: server.dll:0x12b3bc8

void EntitySetThinkImpl(CBaseEntity* pSelf, void* pfnThink, float flTime, const char* pszContext, void* pExtra); // src: server.dll:0x3a5850
void EntitySetWorldBoundsImpl(CBaseEntity* pSelf, Vector vMin, Vector vMax);                                      // src: server.dll:0x81e9e0
void CreditsBaseUpdateOnRemove(CBaseEntity* pSelf);                                                               // src: server.dll:0x7d8a60
void CreditsRollOutro();                                                                                          // src: server.dll:0x82f320
void EntityBaseActivate(CBaseEntity* pSelf, int32_t nArg);                                                        // src: server.dll:0x7d06f0
void CollisionPairEnableImpl(CBaseEntity* pSelf, void* pA, void* pB, void* pC);                                   // src: server.dll:0x8880c0
void WorldBaseSpawn(CBaseEntity* pSelf);                                                                          // src: server.dll:0x7d9390

} // namespace ServerEntityWorldDetail

class CBaseEntityLeafOps : public CBaseEntity {
public:
    void ClearThink();                                           // server.dll:0x835590 (31 B)
    void SetWorldBounds(const Vector& vMin, const Vector& vMax); // server.dll:0x81ed70 (60 B)
};
static_assert(sizeof(CBaseEntityLeafOps) == sizeof(CBaseEntity), "CBaseEntityLeafOps size");

// ---- CPointWorldText (schema server.dll.json: sizeof 0x898, 11 fields, base CModelPointEntity 0x638) ----
class CPointWorldText : public CModelPointEntity {
public:
    void InputEnable();  // server.dll:0x9114e0 (57 B, exact-refs)
    void InputDisable(); // server.dll:0x911520 (57 B, exact-refs)
    void InputSetMessage(inputdata_t& inputdata);    // server.dll:0x911560
    void InputSetIntMessage(inputdata_t& inputdata); // server.dll:0x911600
    // src: script binding name "SetMessage" in the class description builder server.dll:0x911910
    void SetMessage(const char* pMessage); // server.dll:0x9116b0 (the out-of-line copy; the inputs expand it)

    char m_messageText[512];     // +0x638
    char m_FontName[64];         // +0x838
    bool m_bEnabled;             // +0x878
    bool m_bFullbright;          // +0x879
    float m_flWorldUnitsPerPx;   // +0x87c
    float m_flFontSize;          // +0x880
    float m_flDepthOffset;       // +0x884
    uint32_t m_Color;            // +0x888
    int32_t m_nJustifyHorizontal;// +0x88c
    int32_t m_nJustifyVertical;  // +0x890
    int32_t m_nReorientMode;     // +0x894
};
static_assert(offsetof(CPointWorldText, m_bEnabled) == 0x878, "CPointWorldText::m_bEnabled");
static_assert(sizeof(CPointWorldText) == 0x898, "CPointWorldText size");

// ---- CCreditsOps (schema server.dll.json CCredits: sizeof 0x470, 3 fields, base CPointEntity 0x440) ----
class CCreditsOps : public CPointEntity {
public:
    void OnDestroyCredits(); // server.dll:0x82f2f0 (39 B)

    CEntityOutput m_OnCreditsDone; // +0x440
    bool m_bRolledOutroCredits;    // +0x468
    float m_flLogoLength;          // +0x46c
};
static_assert(offsetof(CCreditsOps, m_bRolledOutroCredits) == 0x468, "CCreditsOps::m_bRolledOutroCredits");
static_assert(sizeof(CCreditsOps) == 0x470, "CCreditsOps size");

// ---- CPointPlayerMoveConstraintOps (schema server.dll.json CPointPlayerMoveConstraint: sizeof 0x490, 6 fields, base CBaseEntity 0x440) ----
class CPointPlayerMoveConstraintOps : public CBaseEntity {
public:
    void ActivateConstraint(int32_t nArg); // server.dll:0x8ff5c0 (40 B)

    float m_flRadius;                     // +0x440
    float m_flConstraintWidth;            // +0x444
    float m_flSpeedFactor;                // +0x448
    float m_flRadiusSquared;              // +0x44c
    CUtlVectorRaw m_hConstrainedPlayers;  // +0x450
    CEntityOutput m_OnConstraintBroken;   // +0x468
};
static_assert(offsetof(CPointPlayerMoveConstraintOps, m_flRadius) == 0x440, "CPointPlayerMoveConstraintOps::m_flRadius");
static_assert(offsetof(CPointPlayerMoveConstraintOps, m_flRadiusSquared) == 0x44c, "CPointPlayerMoveConstraintOps::m_flRadiusSquared");
static_assert(sizeof(CPointPlayerMoveConstraintOps) == 0x490, "CPointPlayerMoveConstraintOps size");

// ---- CLogicCollisionPairOps (schema server.dll.json CLogicCollisionPair: sizeof 0x458, 4 fields, base CLogicalEntity 0x440) ----
class CLogicCollisionPairOps : public CBaseEntity {
public:
    void ActivateCollisionPair(int32_t nArg); // server.dll:0x888280 (57 B)

    CUtlSymbolLarge m_nameAttach1; // +0x440
    CUtlSymbolLarge m_nameAttach2; // +0x448
    bool m_disabled;               // +0x450
    bool m_succeeded;              // +0x451
};
static_assert(offsetof(CLogicCollisionPairOps, m_disabled) == 0x450, "CLogicCollisionPairOps::m_disabled");
static_assert(sizeof(CLogicCollisionPairOps) == 0x458, "CLogicCollisionPairOps size");

class CWorldSpawnOps : public CWorld {
public:
    void OnWorldSpawn(); // server.dll:0x7965f0 (27 B)
};
static_assert(sizeof(CWorldSpawnOps) == sizeof(CWorld), "CWorldSpawnOps size");

bool ServerUtlString_CaseInsensitiveLess(const CUtlStringOwned& lhs, const CUtlStringOwned& rhs); // server.dll:0x7e67b0 (53 B, exact-refs)
