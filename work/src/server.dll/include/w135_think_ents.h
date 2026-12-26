#pragma once
// src: schema (work/schemas/server.dll.json: CPointPush 0x468, CLogicMeasureMovement 0x470, CCommentaryAuto 0x4b8);
//      RTTI (.?AVCPointPush@@, .?AVCLogicMeasureMovement@@, .?AVCCommentaryAuto@@ in server.dll);
//      reads server_entities.h read-only (shared header is frozen).
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

class CEntityKeyValues;
struct inputdata_t;

// ---- CPointPush (schema: sizeof 0x468, base CPointEntity) ----
class CPointPush : public CPointEntity {
public:
    void InputDisable(inputdata_t& inputdata); // server.dll:0x8d8230 (124 B)

    bool m_bEnabled; // +0x440
};
static_assert(offsetof(CPointPush, m_bEnabled) == 0x440, "CPointPush::m_bEnabled");

// ---- CLogicMeasureMovement (schema: sizeof 0x470, base CLogicalEntity) ----
class CLogicMeasureMovement : public CLogicalEntity {
public:
    void FUN_00878360(); // server.dll:0x878360 (252 B)
    void FUN_00878460(const char* pszName); // src: server.dll:0x878460
    void FUN_00878590(const char* pszName); // src: server.dll:0x878590
    void FUN_008786a0(const char* pszName); // src: server.dll:0x8786a0
    void FUN_008787b0(const char* pszName); // src: server.dll:0x8787b0
    void FUN_00878e20(); // server.dll:0x878e20 (137 B)

    const char* m_strMeasureTarget;    // +0x440
    const char* m_strMeasureReference; // +0x448
    const char* m_strTargetReference;  // +0x450
    CBaseHandle m_hMeasureTarget;      // +0x458
    CBaseHandle m_hMeasureReference;   // +0x45c
    CBaseHandle m_hTarget;             // +0x460
    CBaseHandle m_hTargetReference;    // +0x464
    float m_flScale;                   // +0x468
    int32_t m_nMeasureType;            // +0x46c
};
static_assert(offsetof(CLogicMeasureMovement, m_strMeasureTarget) == 0x440, "CLogicMeasureMovement::m_strMeasureTarget");
static_assert(offsetof(CLogicMeasureMovement, m_nMeasureType) == 0x46c, "CLogicMeasureMovement::m_nMeasureType");
static_assert(sizeof(CLogicMeasureMovement) == 0x470, "CLogicMeasureMovement size");

void FUN_008788c0(); // src: server.dll:0x8788c0 (CLogicMeasureMovement think function)

// ---- CCommentaryAuto (schema: sizeof 0x4b8, base CBaseEntity) ----
class CCommentaryAuto : public CBaseEntity {
public:
    void FUN_008106b0(CEntityKeyValues* pKV); // server.dll:0x8106b0 (104 B, vtable slot 7)

    CEntityOutput m_OnCommentaryNewGame;            // +0x440
    CEntityOutput m_OnCommentaryMidGame;            // +0x468
    CEntityOutput m_OnCommentaryMultiplayerSpawn;   // +0x490
};
static_assert(offsetof(CCommentaryAuto, m_OnCommentaryNewGame) == 0x440, "CCommentaryAuto::m_OnCommentaryNewGame");
static_assert(sizeof(CCommentaryAuto) == 0x4b8, "CCommentaryAuto size");
