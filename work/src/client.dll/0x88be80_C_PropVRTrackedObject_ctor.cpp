// src: RTTI (.?AVC_PropVRTrackedObject@@ in client.dll, vtable 0xe96d30);
//      schema (work/schemas/client.dll.json C_PropVRTrackedObject, sizeof 0x990)

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/client_networkvar.h"
#include "source2/tier1/utlvector.h"

struct matrix3x4_t {
    float m_flMatVal[3][4];
};
static_assert(sizeof(matrix3x4_t) == 0x30, "matrix3x4_t size");

void SetIdentityMatrix(matrix3x4_t& matrix); // src: client.dll:0xadc700

class IVRFlyListener {
public:
    virtual void OnVRFly();
};

class IFakeVRMoveListener {
public:
    virtual void OnFakeVRMove();
};

class C_PropVRTrackedObject : public C_BaseAnimating,
                              public IVRFlyListener,
                              public IFakeVRMoveListener,
                              public IBoneTransformOverride {
public:
    C_PropVRTrackedObject();

    matrix3x4_t m_mClientTransform;                                 // +0x8b0
    Vector m_vClientScale;                                          // +0x8e0
    CUtlVector<matrix3x4_t> m_vecRenderModelComponentTransforms;    // +0x8f0
    CNetworkVarBase<bool> m_bIsTracking;                            // +0x908
    CNetworkVectorBase<Vector> m_vTrackedPosition;                  // +0x90c
    QAngle m_qTrackedAngles;                                        // +0x918
    Vector m_vPhysicallyConstrainedPosition;                        // +0x924
    QAngle m_qPhysicallyConstrainedAngles;                          // +0x930
    Vector m_vWeldTransformPosition;                                // +0x93c
    QAngle m_qWeldTransformAngles;                                  // +0x948
    CNetworkVarBase<bool> m_bClientIsAuthoritativeForTransform;     // +0x954
    CNetworkVarBase<bool> m_bIsInContact;                           // +0x955
    CNetworkVarBase<bool> m_bIsInContactTeleportClip;               // +0x956
    CNetworkVectorBase<Vector> m_vTeleportClipPos;                  // +0x958
    CNetworkVarBase<bool> m_bIsInContactSolidPostTeleportClip;      // +0x964
    CNetworkVectorBase<Vector> m_vSolidPostTeleportClipPos;         // +0x968
    CNetworkVectorBase<Vector> m_vLocalPosition;                    // +0x974
    QAngle m_qLocalAngles;                                          // +0x980
};
static_assert(offsetof(C_PropVRTrackedObject, m_mClientTransform) == 0x8b0, "m_mClientTransform");
static_assert(offsetof(C_PropVRTrackedObject, m_vClientScale) == 0x8e0, "m_vClientScale");
static_assert(offsetof(C_PropVRTrackedObject, m_vecRenderModelComponentTransforms) == 0x8f0, "m_vecRenderModelComponentTransforms");
static_assert(offsetof(C_PropVRTrackedObject, m_bIsTracking) == 0x908, "m_bIsTracking");
static_assert(offsetof(C_PropVRTrackedObject, m_qLocalAngles) == 0x980, "m_qLocalAngles");
static_assert(sizeof(C_PropVRTrackedObject) == 0x990, "C_PropVRTrackedObject size");

// client.dll:0x88be80 (306 B)
C_PropVRTrackedObject::C_PropVRTrackedObject()
    : m_vClientScale(1.0f, 1.0f, 1.0f)
    , m_qTrackedAngles(0.0f, 0.0f, 0.0f)
    , m_vPhysicallyConstrainedPosition(0.0f, 0.0f, 0.0f)
    , m_qPhysicallyConstrainedAngles(0.0f, 0.0f, 0.0f)
    , m_vWeldTransformPosition(0.0f, 0.0f, 0.0f)
    , m_qWeldTransformAngles(0.0f, 0.0f, 0.0f)
    , m_qLocalAngles(0.0f, 0.0f, 0.0f)
{
    SetIdentityMatrix(m_mClientTransform);
}
