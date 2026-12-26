#pragma once
// src: RTTI .?AVC_PoseController@@; schema C_PoseController (client.dll, sizeof 0x530, 15 fields, base C_BaseEntity);
//      public SDK hl2/episodic c_point_posecontroller.h (MAX_POSE_CONTROLLED_PROPS = 4; member order differs here);
//      schema class ops client.dll:0x29b7c0 (inline constructor).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_networkvar.h"
#include "interpolated_value.h"

class ISchemaSystemTypeScope;

// src: schema enum PoseController_FModType_t (registered by name in op 0)
enum PoseController_FModType_t : int32_t;

class C_PoseController : public C_BaseEntity {
public:
    C_PoseController() { m_fCurrentFMod = 0.0f; }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)

    CNetworkVarBase<bool> m_bPoseValueParity;                  // +0x04d8
    CNetworkVarBase<float> m_fPoseValue;                // +0x04dc
    CNetworkVarBase<float> m_fInterpolationDuration;    // +0x04e0
    CNetworkVarBase<bool> m_bInterpolationWrap;         // +0x04e4
    CNetworkVarBase<float> m_fCycleFrequency;           // +0x04e8
    CNetworkVarBase<int32_t> m_nFModType;               // +0x04ec (PoseController_FModType_t)
    CNetworkVarBase<float> m_fFModTimeOffset;           // +0x04f0
    CNetworkVarBase<float> m_fFModRate;                 // +0x04f4
    CNetworkVarBase<float> m_fFModAmplitude;            // +0x04f8
    CHandle<C_BaseAnimating> m_hProps[4];               // +0x04fc
    uint8_t m_chPoseIndex[4];                           // +0x050c
    bool m_bOldPoseValueParity;                         // +0x0510
    float m_fCurrentPoseValue;                          // +0x0514
    float m_fCurrentFMod;                               // +0x0518
    CInterpolatedValue m_PoseTransitionValue;           // +0x051c
};
static_assert(offsetof(C_PoseController, m_hProps) == 0x4fc, "C_PoseController::m_hProps");
static_assert(offsetof(C_PoseController, m_PoseTransitionValue) == 0x51c, "C_PoseController::m_PoseTransitionValue");
static_assert(sizeof(C_PoseController) == 0x530, "C_PoseController size");
