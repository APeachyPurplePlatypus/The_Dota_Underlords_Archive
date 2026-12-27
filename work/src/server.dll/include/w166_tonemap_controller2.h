#pragma once
// src: RTTI CTonemapController2; schema CTonemapController2 (server.dll.json: sizeof 0x460, base CBaseEntity 0x440);
//      datamap_t server.dll:0x11523e8 (dataClassName "CTonemapController2", 16 fields; filled by 0x3bf6f0 with the
//      input table @0x1151d68: InputEnable/InputDisable and the seven InputSet* handlers 0x3c0130..0x3c05d0)
//      str "InputSetMinExposure" ... "InputSetAccelerateExposureDown"
// Class declaration first drafted in work/cal/w153_nsc_order/CTonemapController2_nv.h (same members).
// The exposure parameters are networked variables (networkvar.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "networkvar.h"
#include "pose_controller_inputs.h" // CEntityInputData / CEntityInputValue

// src: server.dll:0x3c2130 (variant value to float conversion shared by the Tonemap/Fog float inputs; name unknown)
bool VariantToFloat(const CEntityInputValue* pValue, float* pOut);

class CTonemapController2 : public CBaseEntity {
public:
    typedef CTonemapController2 ThisClass;

    void Spawn(const CEntityKeyValues* pKeyValues); // slot 7, server.dll:0x3bfc10
    void Activate(int nActivateType) override;      // slot 9, server.dll:0x3bfcd0
    void UpdateOnRemove() override;                 // slot 10, server.dll:0x3bfde0

    void InputEnable(const CEntityInputData& inputdata);                    // src: str "InputEnable", server.dll:0x3c0210
    void InputDisable(const CEntityInputData& inputdata);                   // src: str "InputDisable", server.dll:0x3c0310
    void InputSetMinExposure(const CEntityInputData& inputdata);            // src: str "InputSetMinExposure"
    void InputSetMaxExposure(const CEntityInputData& inputdata);            // src: str "InputSetMaxExposure"
    void InputSetPercentTarget(const CEntityInputData& inputdata);          // src: str "InputSetPercentTarget"
    void InputSetPercentBrightPixels(const CEntityInputData& inputdata);    // src: str "InputSetPercentBrightPixels"
    void InputSetMinAverageLuminosity(const CEntityInputData& inputdata);   // src: str "InputSetMinAverageLuminosity"
    void InputSetRate(const CEntityInputData& inputdata);                   // src: str "InputSetRate"
    void InputSetAccelerateExposureDown(const CEntityInputData& inputdata); // src: str "InputSetAccelerateExposureDown"

    CNetworkVar(float, m_flAutoExposureMin);            // src: schema +0x440
    CNetworkVar(float, m_flAutoExposureMax);            // src: schema +0x444
    CNetworkVar(float, m_flTonemapPercentTarget);       // src: schema +0x448
    CNetworkVar(float, m_flTonemapPercentBrightPixels); // src: schema +0x44c
    CNetworkVar(float, m_flTonemapMinAvgLum);           // src: schema +0x450
    CNetworkVar(float, m_flRate);                       // src: schema +0x454
    CNetworkVar(float, m_flAccelerateExposureDown);     // src: schema +0x458
    bool m_bMaster;                                     // +0x45c the spawn key with hash 0xfa29cf3d; guess: name (not in the schema)
};
static_assert(offsetof(CTonemapController2, m_flAutoExposureMin) == 0x440, "m_flAutoExposureMin");
static_assert(offsetof(CTonemapController2, m_flAccelerateExposureDown) == 0x458, "m_flAccelerateExposureDown");
static_assert(offsetof(CTonemapController2, m_bMaster) == 0x45c, "m_bMaster");
static_assert(sizeof(CTonemapController2) == 0x460, "CTonemapController2 size");
