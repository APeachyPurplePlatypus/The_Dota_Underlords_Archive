#pragma once
// src: RTTI (.?AVCLogicCase@@ in server.dll); schema (work/schemas/server.dll.json: CLogicCase sizeof 0x780, base
//      CLogicalEntity: m_nCase +0x440 [16 x CUtlSymbolLarge], m_nShuffleCases +0x4c0, m_nLastShuffleCase +0x4c4,
//      m_uchShuffleCaseMap +0x4c8 [16], m_OnCase +0x4d8 [16 outputs], m_OnDefault +0x758);
//      datadesc server.dll:0x884630 ("InputValue"/"InValue" -> 0x884bf0, "InputPickRandom" -> 0x884d40).
// Own declaration with the outputs as CEntityIOOutput (w176_entity_io.h); the shared server_logic_case.h declares
// only Spawn and uses CEntityOutput.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "w176_entity_io.h"

// Source dbg.h DBG_INTERFACE: the level form is exported with C linkage (shipped IAT name "DevMsg").
extern "C" __declspec(dllimport) void DevMsg(int level, const char* pMsgFormat, ...); // src: imp:tier0.dll!DevMsg

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2); // src: imp:tier0.dll!V_stricmp_fast

const char* FUN_00b155d0(CEntityIdentity* pIdentity); // src: server.dll:0xb155d0 (entity debug name; name unknown)

// src: Source vstdlib/random.h
class IUniformRandomStream {
public:
    virtual void SetSeed(int iSeed) = 0;
    virtual float RandomFloat(float flMinVal = 0.0f, float flMaxVal = 1.0f) = 0;
    virtual int RandomInt(int iMinVal, int iMaxVal) = 0;
};
extern IUniformRandomStream* random; // src: server.dll:0x11a6f38

#define MAX_LOGIC_CASES 16 // src: Source logic_case (schema: 16 m_nCase / m_OnCase entries)

class CLogicCase : public CLogicalEntity {
public:
    CLogicCase(); // server.dll:0x88a530
    // slot 1: the implicit destructor, scalar deleting form server.dll:0x88a730 (217 B)

    void InputValue(inputdata_t& inputdata);              // server.dll:0x884bf0 ("InValue")
    void InputPickRandom(inputdata_t& inputdata);         // server.dll:0x884d40
    void InputPickRandomShuffle(inputdata_t& inputdata);  // server.dll:0x884e50

    const char* GetDebugName() const { return FUN_00b155d0(m_pEntity); }

    CUtlSymbolLarge m_nCase[MAX_LOGIC_CASES];          // +0x440
    int32_t m_nShuffleCases;                           // +0x4c0
    int32_t m_nLastShuffleCase;                        // +0x4c4
    uint8_t m_uchShuffleCaseMap[MAX_LOGIC_CASES];      // +0x4c8
    CEntityIOOutput m_OnCase[MAX_LOGIC_CASES];         // +0x4d8
    CEntityOutputTemplate<CVariantBase<>> m_OnDefault; // +0x758
};
static_assert(offsetof(CLogicCase, m_nShuffleCases) == 0x4c0, "CLogicCase::m_nShuffleCases");
static_assert(offsetof(CLogicCase, m_OnCase) == 0x4d8, "CLogicCase::m_OnCase");
static_assert(offsetof(CLogicCase, m_OnDefault) == 0x758, "CLogicCase::m_OnDefault");
static_assert(sizeof(CLogicCase) == 0x780, "CLogicCase size");
