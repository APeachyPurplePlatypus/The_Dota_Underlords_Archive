#pragma once
// src: RTTI (.?AVCPointValueRemapper@@ in server.dll); schema (work/schemas/server.dll.json: CPointValueRemapper 0x640,
//      base CBaseEntity 0x440); input names from the CPointValueRemapper input table built at server.dll:0x90b110
//      ("Enable", "Disable", "SetMomentumType", "SetMomentumModifier", "SetSnapValue", "SetEngageDistance",
//      "SetDisengageistance" [sic]).
// Own declaration up to m_flSnapValue; the fields the inputs write are networked variables (networkvar.h).
#define SOURCE2_NO_GLOBAL_NEW
#include <stdlib.h>
#include "../../../include/source2/server_entities.h"
#include "networkvar.h"
#include "w165_variant_string.h"


class CPointValueRemapper : public CBaseEntity {
public:
    typedef CPointValueRemapper ThisClass;

    // Input table handlers: only the value (last parameter) is read. guess: parameter list before the value.
    void InputSetMomentumType(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value);       // server.dll:0x910a10
    void InputSetMomentumModifier(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value);   // server.dll:0x910aa0
    void InputSetSnapValue(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value);          // server.dll:0x910b50
    void InputSetEngageDistance(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value);     // server.dll:0x910c00
    void InputSetDisengageDistance(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value);  // server.dll:0x910cb0

    bool m_bDisabled;                          // +0x440
    bool m_bUpdateOnClient;                    // +0x441
    alignas(4) int32_t m_nInputType;           // +0x444
    int64_t m_iszRemapLineStartName;           // +0x448
    int64_t m_iszRemapLineEndName;             // +0x450
    CBaseHandle m_hRemapLineStart;             // +0x458
    CBaseHandle m_hRemapLineEnd;               // +0x45c
    float m_flMaximumChangePerSecond;          // +0x460
    CNetworkVar(float, m_flDisengageDistance); // +0x464
    CNetworkVar(float, m_flEngageDistance);    // +0x468
    uint32_t m_bRequiresUseKey;                // +0x46c
    int64_t m_nOutputType;                     // +0x470
    int64_t m_iszOutputEntityName;             // +0x478
    int64_t m_iszOutputEntity2Name;            // +0x480
    int64_t m_iszOutputEntity3Name;            // +0x488
    int64_t m_iszOutputEntity4Name;            // +0x490
    CUtlVectorRaw m_hOutputEntities;           // +0x498..+0x4b0
    int32_t m_nHapticsType;                    // +0x4b0
    CNetworkVar(int32_t, m_nMomentumType);     // +0x4b4
    CNetworkVar(float, m_flMomentumModifier);  // +0x4b8
    CNetworkVar(float, m_flSnapValue);         // +0x4bc
};
static_assert(offsetof(CPointValueRemapper, m_flDisengageDistance) == 0x464, "CPointValueRemapper::m_flDisengageDistance");
static_assert(offsetof(CPointValueRemapper, m_hOutputEntities) == 0x498, "CPointValueRemapper::m_hOutputEntities");
static_assert(offsetof(CPointValueRemapper, m_nMomentumType) == 0x4b4, "CPointValueRemapper::m_nMomentumType");
static_assert(offsetof(CPointValueRemapper, m_flSnapValue) == 0x4bc, "CPointValueRemapper::m_flSnapValue");
