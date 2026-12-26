// src: RTTI (.?AVC_PropVRTrackedObject@@ in client.dll, vtable 0xe96d30;
//      .?AVC_PropVRHand@@, vtable 0xe979a8;
//      str "vr_hand_origin" @ 0xe93ad8, "vr_controller_gg_hold" @ 0xe93a90, "vr_controller_use" @ 0xe93ac0)
// Schema provenance: work/schemas/client.dll.json C_PropVRTrackedObject (0x990) & C_PropVRHand (0x1048)
// Reconstructed Source 2 C_PropVRHand straight-line virtual methods (3 RVAs):
//   OnPostDataChanged (0x889c60, 45 B, slot 9; guess: name, as in the slot 9 overrides recorded before), GetUseAngles (0x889e60, 192 B, slot 280),
//   GetHoverTransform (0x88a090, 169 B, slot 282).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct matrix3x4_t {
    float m[3][4];
    QAngle ToAngles() const; // src: client.dll:0xad9950
};
static_assert(sizeof(matrix3x4_t) == 0x30, "matrix3x4_t size");

class IVRFlyListener {
public:
    virtual void v0();
};
static_assert(sizeof(IVRFlyListener) == 0x08, "IVRFlyListener size");

class IFakeVRMoveListener {
public:
    virtual void v0();
};
static_assert(sizeof(IFakeVRMoveListener) == 0x08, "IFakeVRMoveListener size");

class IVRHandSkeletonProxy {
public:
    virtual void v0();
};
static_assert(sizeof(IVRHandSkeletonProxy) == 0x08, "IVRHandSkeletonProxy size");

struct CVRMathHelpers {
    static bool GetAttachmentLocalMatrix(C_BaseAnimating* pEnt, uint8_t nAttachment, matrix3x4_t* pOut); // src: client.dll:0x5e8060
    static void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out);      // src: client.dll:0xad80a0
    static void TrackedObjectOnPostDataChanged(class C_PropVRTrackedObject* pObj, uint32_t nUpdateType); // src: client.dll:0x88ca60
};

// Schema: work/schemas/client.dll.json C_PropVRTrackedObject (sizeof 0x990)
class C_PropVRTrackedObject : public C_BaseAnimating,
                              public IVRFlyListener,
                              public IFakeVRMoveListener,
                              public IBoneTransformOverride {
public:
    virtual bool ShouldShowAttachment();        // slot 260 (+0x820)
    virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264(); virtual void v265();
    virtual matrix3x4_t GetTrackedTransform();  // slot 266 (+0x850)
    virtual void v267();
    virtual Vector GetTrackedOrigin();          // slot 268 (+0x860)
    virtual QAngle GetTrackedAngles();          // slot 269 (+0x868)
    virtual void v270(); virtual void v271(); virtual void v272(); virtual void v273(); virtual void v274();

    matrix3x4_t m_mClientTransform;                       // +0x08b0
    Vector m_vClientScale;                                // +0x08e0
    int32_t m_nClientScaleAlign;                          // +0x08ec
    CUtlVectorRaw m_vecRenderModelComponentTransforms;    // +0x08f0
    bool m_bIsTracking;                                   // +0x0908
    uint8_t m_bIsTrackingAlign[3];                        // +0x0909
    Vector m_vTrackedPosition;                            // +0x090c
    QAngle m_qTrackedAngles;                              // +0x0918
    Vector m_vPhysicallyConstrainedPosition;              // +0x0924
    QAngle m_qPhysicallyConstrainedAngles;                // +0x0930
    Vector m_vWeldTransformPosition;                      // +0x093c
    QAngle m_qWeldTransformAngles;                        // +0x0948
    bool m_bClientIsAuthoritativeForTransform;            // +0x0954
    bool m_bIsInContact;                                  // +0x0955
    bool m_bIsInContactTeleportClip;                      // +0x0956
    uint8_t m_bTeleportClipAlign;                         // +0x0957
    Vector m_vTeleportClipPos;                            // +0x0958
    bool m_bIsInContactSolidPostTeleportClip;             // +0x0964
    uint8_t m_bSolidPostTeleportAlign[3];                 // +0x0965
    Vector m_vSolidPostTeleportClipPos;                   // +0x0968
    Vector m_vLocalPosition;                              // +0x0974
    QAngle m_qLocalAngles;                                // +0x0980
    int32_t m_nTrackedObjectTail;                         // +0x098c
};
static_assert(offsetof(C_PropVRTrackedObject, m_mClientTransform) == 0x8b0, "C_PropVRTrackedObject::m_mClientTransform offset");
static_assert(offsetof(C_PropVRTrackedObject, m_bIsTracking) == 0x908, "C_PropVRTrackedObject::m_bIsTracking offset");
static_assert(sizeof(C_PropVRTrackedObject) == 0x990, "C_PropVRTrackedObject size");

// Schema: work/schemas/client.dll.json C_PropVRHand (sizeof 0x1048)
class C_PropVRHand : public C_PropVRTrackedObject, public IVRHandSkeletonProxy {
public:
    void OnPostDataChanged(uint32_t nUpdateType);
    QAngle GetUseAngles();
    matrix3x4_t GetHoverTransform();

    inline bool ComputeUseTransform() {
        if (m_nAttachUseIndex == 0) {
            m_nAttachUseIndex = LookupAttachment("vr_controller_use");
        }
        if (m_nAttachUseIndex != 0) {
            matrix3x4_t localMat;
            if (CVRMathHelpers::GetAttachmentLocalMatrix(this, m_nAttachUseIndex, &localMat)) {
                matrix3x4_t worldMat;
                CVRMathHelpers::ConcatTransforms(GetTrackedTransform(), localMat, worldMat);
                m_matUseTransform = worldMat;
                return true;
            }
        }
        return false;
    }

    void* m_pHandSkeletonState;                  // +0x0998 (ctor 0x88ae95)
    int32_t m_nHandSkeletonFlags;                // +0x09a0 (ctor 0x88ae9c)
    Vector m_vHandSkeletonOrigin;                // +0x09a4 (ctor 0x88aeb1)
    QAngle m_qHandSkeletonAngles;                // +0x09b0 (ctor 0x88aecd)
    int32_t m_nHandBoneCacheLo;                  // +0x09bc (ctor 0x88aefa)
    int32_t m_nHandBoneCacheHi;                  // +0x09c0
    Vector m_vHandSkeletonVelocity;              // +0x09c4
    CBaseHandle m_hActiveHandAttachment;         // +0x09d0
    CBaseHandle m_hHMDAvatar;                    // +0x09d4
    bool m_bVrSkeletonActive;                    // +0x09d8
    uint8_t m_bVrSkeletonAlign[3];               // +0x09d9
    int32_t m_nVrBoneCount;                      // +0x09dc
    uint32_t m_unVrCompressedBoneTransformsSize; // +0x09e0
    uint8_t m_vrCompressedBoneTransforms[1060];  // +0x09e4 (schema span 1060 B)
    CUtlVectorRaw m_hAttachments;                // +0x0e08
    bool m_bInitialized;                         // +0x0e20
    bool m_bIsInView;                            // +0x0e21
    uint16_t m_bIsInViewAlign;                   // +0x0e22
    int32_t m_nHandID;                           // +0x0e24
    float m_flTriggerAnalogValue;                // +0x0e28
    float m_flGripAnalogValue;                   // +0x0e2c
    float m_flFinger0;                           // +0x0e30
    float m_flFinger1;                           // +0x0e34
    float m_flFinger2;                           // +0x0e38
    float m_flFinger3;                           // +0x0e3c
    float m_flFinger4;                           // +0x0e40
    float m_flFingerSplay0;                      // +0x0e44
    float m_flFingerSplay1;                      // +0x0e48
    float m_flFingerSplay2;                      // +0x0e4c
    float m_flFingerSplay3;                      // +0x0e50
    float m_flTrackpadAnalogValueX;              // +0x0e54
    float m_flTrackpadAnalogValueY;              // +0x0e58
    float m_flJoystickAnalogValueX;              // +0x0e5c
    float m_flJoystickAnalogValueY;              // +0x0e60
    bool m_bCanPerformUse;                       // +0x0e64
    bool m_bTipTransformInitialized;             // +0x0e65
    uint16_t m_bTipTransformAlign;               // +0x0e66
    Vector m_localTipOrigin;                     // +0x0e68
    QAngle m_localTipAngles;                     // +0x0e74
    float m_flHapticPulseTime;                   // +0x0e80
    int32_t m_nHapticPulseInterval;              // +0x0e84
    uint8_t m_InteractionMgr[224];               // +0x0e88 (schema span 224 B)
    matrix3x4_t m_matUseTransform;               // +0x0f68
    uint8_t m_nAttachUseIndex;                   // +0x0f98
    uint8_t m_nAttachUseAlign[3];                // +0x0f99
    matrix3x4_t m_matHoldTransform;              // +0x0f9c
    uint8_t m_nAttachHoldIndex;                  // +0x0fcc
    uint8_t m_nAttachHoldAlign[3];               // +0x0fcd
    matrix3x4_t m_matHoverTransform;             // +0x0fd0
    uint8_t m_nAttachHoverIndex;                 // +0x1000
    uint8_t m_nAttachOriginIndex;                // +0x1001
    uint16_t m_nAttachOriginAlign;               // +0x1002
    uint8_t m_LiteralHandType[52];               // +0x1004 (schema span 52 B)
    bool m_bAttachedToTrackedBody;               // +0x1038
    bool m_bWaitingToAttach;                     // +0x1039
    uint16_t m_bWaitingToAttachAlign;            // +0x103a
    int32_t m_nTailHandle;                       // +0x103c (ctor 0x88b3d0)
    void* m_pTailState;                          // +0x1040 (ctor 0x88b3da)
};
static_assert(offsetof(C_PropVRHand, m_hActiveHandAttachment) == 0x9d0, "C_PropVRHand::m_hActiveHandAttachment offset");
static_assert(offsetof(C_PropVRHand, m_hAttachments) == 0xe08, "C_PropVRHand::m_hAttachments offset");
static_assert(offsetof(C_PropVRHand, m_matUseTransform) == 0xf68, "C_PropVRHand::m_matUseTransform offset");
static_assert(offsetof(C_PropVRHand, m_nAttachUseIndex) == 0xf98, "C_PropVRHand::m_nAttachUseIndex offset");
static_assert(offsetof(C_PropVRHand, m_matHoverTransform) == 0xfd0, "C_PropVRHand::m_matHoverTransform offset");
static_assert(offsetof(C_PropVRHand, m_nAttachHoverIndex) == 0x1000, "C_PropVRHand::m_nAttachHoverIndex offset");
static_assert(offsetof(C_PropVRHand, m_nAttachOriginIndex) == 0x1001, "C_PropVRHand::m_nAttachOriginIndex offset");
static_assert(sizeof(C_PropVRHand) == 0x1048, "C_PropVRHand size");

// client.dll:0x889c60 (45 B, slot 9)
void C_PropVRHand::OnPostDataChanged(uint32_t nUpdateType) {
    CVRMathHelpers::TrackedObjectOnPostDataChanged(this, nUpdateType);
    m_nAttachOriginIndex = LookupAttachment("vr_hand_origin");
}

// client.dll:0x889e60 (192 B, slot 280)
QAngle C_PropVRHand::GetUseAngles() {
    if (ComputeUseTransform()) {
        return m_matUseTransform.ToAngles();
    }
    return GetTrackedAngles();
}

// client.dll:0x88a090 (169 B, slot 282)
matrix3x4_t C_PropVRHand::GetHoverTransform() {
    if (m_nAttachHoverIndex == 0) {
        m_nAttachHoverIndex = LookupAttachment("vr_controller_gg_hold");
    }
    if (m_nAttachHoverIndex != 0 && GetAttachment(m_nAttachHoverIndex, &m_matHoverTransform)) {
        return m_matHoverTransform;
    }
    return GetTrackedTransform();
}
