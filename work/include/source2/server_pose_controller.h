#pragma once
// src: RTTI (.?AVCPoseController@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPoseController 0x490 [14 fields], base CBaseEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPoseController header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_entities.h"

namespace PoseControllerDetail {

void PoseControllerThinkThunk(); // src: server.dll:0x2098dc

struct CPoseInputVariant {
    const char* m_pszValue; // +0x00
    uint16_t m_nFieldType;  // +0x08
    uint16_t m_nFlags;      // +0x0a
    uint32_t m_nReserved;   // +0x0c
};
static_assert(offsetof(CPoseInputVariant, m_nFieldType) == 0x08, "CPoseInputVariant::m_nFieldType");

struct CPoseInputData {
    void* m_pActivator;          // +0x00
    void* m_pCaller;             // +0x08
    CPoseInputVariant m_Value;   // +0x10
};
static_assert(offsetof(CPoseInputData, m_Value) == 0x10, "CPoseInputData::m_Value");

void VariantToString(const CPoseInputVariant* pVar, char* pszOut, int32_t nBufLen); // src: server.dll:0x0a35d0
extern char g_szPoseVariantScratch[512];                                            // src: server.dll:0x125e370

} // namespace PoseControllerDetail

// ---- CPoseController (schema server.dll.json: sizeof 0x490, 14 fields, base CBaseEntity 0x440) ----
class CPoseController : public CBaseEntity {
public:
    void Spawn(CEntityKeyValues* pKV);                                              // server.dll:0x900a70 (188 B)
    void SetPoseParameterName(const char* pszName);                                 // src: server.dll:0x900f60
    void InputSetPoseParameterName(const PoseControllerDetail::CPoseInputData& in); // server.dll:0x9010e0 (99 B)
    void InputGetFMod(const PoseControllerDetail::CPoseInputData& in);              // server.dll:0x901690 (101 B); Source SDK point_posecontroller.cpp

    bool m_bPoseValueParity;              // +0x440
    float m_fPoseValue;                   // +0x444
    float m_fInterpolationDuration;       // +0x448
    bool m_bInterpolationWrap;            // +0x44c
    float m_fCycleFrequency;              // +0x450
    int32_t m_nFModType;                  // +0x454
    float m_fFModTimeOffset;              // +0x458
    float m_fFModRate;                    // +0x45c
    float m_fFModAmplitude;               // +0x460
    CBaseHandle m_hProps[4];              // +0x464..+0x474
    uint8_t m_chPoseIndex[4];             // +0x474..+0x478
    bool m_bDisablePropLookup;            // +0x478
    CUtlSymbolLarge m_iszPropName;        // +0x480
    CUtlSymbolLarge m_iszPoseParameterName;// +0x488
};
static_assert(offsetof(CPoseController, m_bPoseValueParity) == 0x440, "m_bPoseValueParity");
static_assert(offsetof(CPoseController, m_fPoseValue) == 0x444, "m_fPoseValue");
static_assert(offsetof(CPoseController, m_hProps) == 0x464, "m_hProps");
static_assert(offsetof(CPoseController, m_chPoseIndex) == 0x474, "m_chPoseIndex");
static_assert(offsetof(CPoseController, m_bDisablePropLookup) == 0x478, "m_bDisablePropLookup");
static_assert(offsetof(CPoseController, m_iszPropName) == 0x480, "m_iszPropName");
static_assert(offsetof(CPoseController, m_iszPoseParameterName) == 0x488, "m_iszPoseParameterName");
static_assert(sizeof(CPoseController) == 0x490, "CPoseController size");
