#pragma once
// src: RTTI CPoseController; schema (work/schemas/server.dll.json: CPoseController 0x490, base CBaseEntity 0x440)
// Own declaration with the client-networked scalars (client schema C_PoseController) as CNetworkVarBase wrappers
// (w145_netvar.h); the shared server_pose_controller.h (frozen) declares them as plain fields.
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "w145_netvar.h"

// Input payload handed to Input* handlers: value at +0x10, field type at +0x18 (0x22 = double).
struct CPoseInputValue {
    union {
        float m_flValue;
        double m_dValue;
    };
    uint16_t m_nFieldType; // +0x08
    uint16_t m_nFlags;     // +0x0a
};
struct CPoseInputData {
    CBaseEntity* m_pActivator; // +0x00
    CBaseEntity* m_pCaller;    // +0x08
    CPoseInputValue m_Value;   // +0x10
};
static_assert(offsetof(CPoseInputData, m_Value) == 0x10, "CPoseInputData::m_Value");
static_assert(offsetof(CPoseInputValue, m_nFieldType) == 0x08, "CPoseInputValue::m_nFieldType");

class CPoseController : public CBaseEntity {
public:
    CNetworkVarBase<bool, CPoseController, 0x440> m_bPoseValueParity;        // +0x440
    CNetworkVarBase<float, CPoseController, 0x444> m_fPoseValue;             // +0x444
    CNetworkVarBase<float, CPoseController, 0x448> m_fInterpolationDuration; // +0x448
    CNetworkVarBase<bool, CPoseController, 0x44c> m_bInterpolationWrap;      // +0x44c
    CNetworkVarBase<float, CPoseController, 0x450> m_fCycleFrequency;        // +0x450
    CNetworkVarBase<int32_t, CPoseController, 0x454> m_nFModType;            // +0x454
    CNetworkVarBase<float, CPoseController, 0x458> m_fFModTimeOffset;        // +0x458
    CNetworkVarBase<float, CPoseController, 0x45c> m_fFModRate;              // +0x45c
    CNetworkVarBase<float, CPoseController, 0x460> m_fFModAmplitude;         // +0x460
    CBaseHandle m_hProps[4];                                                 // +0x464
    uint8_t m_chPoseIndex[4];                                                // +0x474
    bool m_bDisablePropLookup;                                               // +0x478
    CUtlSymbolLarge m_iszPropName;                                           // +0x480
    CUtlSymbolLarge m_iszPoseParameterName;                                  // +0x488

    void SetCurrentPose(float fCurrentPoseValue);           // src: server.dll:0x901700 (applies the pose to every m_hProps entry)
    void SetPoseValue(float fValue);
    void InputSetPoseValue(const CPoseInputData& inputdata); // src: str "InputSetPoseValue" (datadesc, server.dll:0x901150)
};
static_assert(offsetof(CPoseController, m_fPoseValue) == 0x444, "m_fPoseValue");
static_assert(offsetof(CPoseController, m_hProps) == 0x464, "m_hProps");
static_assert(offsetof(CPoseController, m_iszPoseParameterName) == 0x488, "m_iszPoseParameterName");
static_assert(sizeof(CPoseController) == 0x490, "CPoseController size");
