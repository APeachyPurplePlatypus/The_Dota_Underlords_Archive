#pragma once
// src: RTTI (.?AVC_PropVRHand@@, .?AVC_PropVRTrackedObject@@, .?AVC_BaseAnimating@@ in client.dll)
//      schema (work/schemas/client.dll.json C_PropVRTrackedObject sizeof 2448, C_PropVRHand sizeof 4168)
//      str "vr_controller_use" @ 0xe93ac0
// Canonical Source 2 C_PropVRTrackedObject & C_PropVRHand header
// (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct VRMatrix3x4_t;
extern void VRConcatTransforms(const VRMatrix3x4_t& in1, const VRMatrix3x4_t& in2, VRMatrix3x4_t& out); // src: client.dll:0xad80a0

struct VRMatrix3x4_t {
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;

    VRMatrix3x4_t operator*(const VRMatrix3x4_t& rhs) const {
        VRMatrix3x4_t out;
        VRConcatTransforms(*this, rhs, out);
        return out;
    }
};
static_assert(sizeof(VRMatrix3x4_t) == 0x30, "VRMatrix3x4_t size");

template <typename T>
struct CVRUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c
};

template <typename T>
struct CVRUtlVector {
    int32_t m_Size;             // +0x00
    int32_t m_nAlign04;         // +0x04
    CVRUtlMemory<T> m_Memory;   // +0x08
};
static_assert(sizeof(CVRUtlVector<CBaseHandle>) == 0x18, "CVRUtlVector size");

class IVRTrackedObjectInterfaceA {
public:
    virtual void vA00();
};

class IVRTrackedObjectInterfaceB {
public:
    virtual void vB00();
};

class IVRTrackedObjectInterfaceC {
public:
    virtual void vC00();
};

class CVRHMDAvatar : public C_BaseEntity {
public:
    uint8_t m_Opaque4D8[0xf40]; // +0x4d8..+0x1418 // RULE-EXCEPTION: filler-member, opaque HMD avatar prefix before m_bIsLocalVRPlayer (+0x1418)
    bool m_bIsLocalVRPlayer;    // +0x1418
};
static_assert(offsetof(CVRHMDAvatar, m_bIsLocalVRPlayer) == 0x1418, "CVRHMDAvatar::m_bIsLocalVRPlayer");

// guess: names, from the class that client.dll:0x7a000 sets for each value
enum VRControllerType_t {
    VR_CONTROLLER_VIVE = 2,
    VR_CONTROLLER_TOUCH = 3,
    VR_CONTROLLER_RIFT_S = 4,
    VR_CONTROLLER_KNUCKLES_EV1_3 = 5,
    VR_CONTROLLER_KNUCKLES = 6,
    VR_CONTROLLER_WINMR = 7,
    VR_CONTROLLER_WINMR_SAMSUNG = 8,
    VR_CONTROLLER_GENERIC_TRACKED = 9,
    VR_CONTROLLER_COSMOS = 10,
};

class IVRSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual bool IsActive();              // slot 14 (+0x70)
    virtual bool v15();                   // slot 15 (+0x78): tested after IsActive() (client.dll:0x8a1330)
    virtual void v16();
    virtual int GetControllerType(int nHand); // slot 17 (+0x88) guess: name; client.dll:0x7a020 passes 0 and compares with VRControllerType_t
    virtual bool v18();                   // slot 18 (+0x90): tested by client.dll:0x8a1330
    virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30();
    virtual bool IsTrackingPaused();      // slot 31 (+0xf8)
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48();
    virtual void SetWorldScale(float flScale); // slot 49 (+0x188) guess: name; client.dll:0x8874e8 passes the value of the scale ConVar
    virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61();
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74();
    virtual bool IsDashboardOpen();       // slot 75 (+0x258)
    virtual void v76(); virtual void v77();
    virtual bool IsSystemOverlayActive(); // slot 78 (+0x270)
    virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88();
    virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93();
    virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98();
    virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108();
    virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113();
    virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118();
    virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122();
    // slot 123 (+0x3d8) guess: name, from the public OpenVR IVRInput; client.dll:0x838e71
    virtual void TriggerHapticVibrationAction(uint64_t action, float flStartSecondsFromNow, float flDuration, float flFrequency, float flAmplitude, uint64_t ulRestrictToDevice);
};

class IVRHandAttachment : public C_BaseAnimating {
public:
    virtual bool ShouldShowHand(); // slot 260 (+0x820)
};

struct CVRRenderModelInfo {
    uint8_t m_Opaque00[0x218]; // +0x000..+0x218 // RULE-EXCEPTION: filler-member, opaque model header before m_pRenderData (+0x218)
    void* m_pRenderData;       // +0x218
};
static_assert(offsetof(CVRRenderModelInfo, m_pRenderData) == 0x218, "CVRRenderModelInfo::m_pRenderData");

class IVRRenderSceneObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual CVRRenderModelInfo* GetModelInfo(); // slot 9 (+0x48)
};

struct CVRRenderComponentEntry {
    void* m_pReserved00;                  // +0x00
    IVRRenderSceneObject* m_pSceneObject; // +0x08
};

struct CVREntityClassInfo {
    uint8_t m_Opaque00[0x58];    // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque CEntityClassInfo before component table (+0x58)
    uint16_t* m_pComponentSlots; // +0x58
};
static_assert(offsetof(CVREntityClassInfo, m_pComponentSlots) == 0x58, "CVREntityClassInfo::m_pComponentSlots");

struct CVREntityIdentityView {
    uint8_t* m_pComponentBase;        // +0x00
    CVREntityClassInfo* m_pClassInfo; // +0x08
};

struct CVREntityList {
    void* m_pReserved00;            // +0x00
    CEntityIdentity* m_pChunks[64]; // +0x08

    CEntityIdentity* GetIdentity(uint32_t nIdx) const {
        uint32_t nChunk = nIdx >> 9;
        if (nChunk >= 64u) {
            return nullptr;
        }
        CEntityIdentity* pChunk = m_pChunks[nChunk];
        if (!pChunk) {
            return nullptr;
        }
        return &pChunk[nIdx & 0x1FFu];
    }
};

struct CVRSceneNodeView {
    uint8_t m_Opaque00[0x108]; // +0x000..+0x108 // RULE-EXCEPTION: filler-member, opaque CGameSceneNode prefix before m_vecAbsOrigin (+0x108)
    Vector m_vecAbsOrigin;     // +0x108
    QAngle m_angAbsRotation;   // +0x114

    void EnsureAbsTransform();                // src: client.dll:0x259a60
    void SetAbsOrigin(const Vector& vOrigin); // src: client.dll:0x719bf0
    void SetAbsAngles(const QAngle& qAngles); // src: client.dll:0x719f40
};
static_assert(offsetof(CVRSceneNodeView, m_vecAbsOrigin) == 0x108, "CVRSceneNodeView::m_vecAbsOrigin");
static_assert(offsetof(CVRSceneNodeView, m_angAbsRotation) == 0x114, "CVRSceneNodeView::m_angAbsRotation");

extern IVRSystem* g_pVRSystemA;        // src: client.dll:0x111bea8
extern IVRSystem* g_pVRSystemB;        // src: client.dll:0x111bcf8
extern CVREntityList* g_pVREntityList; // src: client.dll:0x1131258
extern int32_t g_nVRRenderComponentIdx;// src: client.dll:0x10a9940

extern bool VRAnimating_GetAttachmentLocalMatrix(C_BaseAnimating* pEnt, uint8_t nAttach, VRMatrix3x4_t* pOut); // src: client.dll:0x5e8060
extern void VRMatrixAngles(const VRMatrix3x4_t& mat, QAngle& angOut);                                          // src: client.dll:0xad9950
extern bool operator!=(const QAngle& a, const QAngle& b);                                                      // src: client.dll:0x090880
extern void VRAngleMatrix(const QAngle& angles, const Vector& position, VRMatrix3x4_t& matrix);                // src: client.dll:0xad5770

class C_PropVRTrackedObject : public C_BaseAnimating,
                              public IVRTrackedObjectInterfaceA,
                              public IVRTrackedObjectInterfaceB,
                              public IVRTrackedObjectInterfaceC {
public:
    virtual void v260();
    virtual void v261();
    virtual void v262();
    virtual void SetTrackedOrigin(const Vector& vOrigin); // slot 263 (+0x838)
    virtual void SetTrackedAngles(const QAngle& qAngles); // slot 264 (+0x840)
    virtual void v265();
    virtual VRMatrix3x4_t GetTrackedTransform();          // slot 266 (+0x850)
    virtual VRMatrix3x4_t EntityToTrackedTransform(const VRMatrix3x4_t& matWorld); // slot 267 (+0x858) client.dll:0x88d240 guess: name; carries a matrix from the entity to m_mClientTransform
    virtual Vector GetTrackedOrigin();                    // slot 268 (+0x860)
    virtual QAngle GetTrackedAngles();                    // slot 269 (+0x868)
    virtual void v270();
    virtual void UpdateHandAttachments();                 // slot 271 (+0x878) client.dll:0x88a4f0; guess: name (twin of server CPropVRHand::UpdateHandAttachments)
    virtual CVRHMDAvatar* GetHMDAvatar();                 // slot 272 (+0x880)
    virtual bool IsUsingLocalTracking();                  // slot 273 (+0x888)

    VRMatrix3x4_t m_mClientTransform;                                 // +0x8b0 (2224)
    Vector m_vClientScale;                                            // +0x8e0 (2272)
    uint32_t m_nAlign8EC;                                             // +0x8ec
    CVRUtlVector<VRMatrix3x4_t> m_vecRenderModelComponentTransforms;  // +0x8f0 (2288)
    bool m_bIsTracking;                                               // +0x908 (2312)
    uint8_t m_nAlign909[3];                                           // +0x909..+0x90c
    Vector m_vTrackedPosition;                                        // +0x90c (2316)
    QAngle m_qTrackedAngles;                                          // +0x918 (2328)
    Vector m_vPhysicallyConstrainedPosition;                          // +0x924 (2340)
    QAngle m_qPhysicallyConstrainedAngles;                            // +0x930 (2352)
    Vector m_vWeldTransformPosition;                                  // +0x93c (2364)
    QAngle m_qWeldTransformAngles;                                    // +0x948 (2376)
    bool m_bClientIsAuthoritativeForTransform;                        // +0x954 (2388)
    bool m_bIsInContact;                                              // +0x955 (2389)
    bool m_bIsInContactTeleportClip;                                  // +0x956 (2390)
    uint8_t m_nAlign957;                                              // +0x957
    Vector m_vTeleportClipPos;                                        // +0x958 (2392)
    bool m_bIsInContactSolidPostTeleportClip;                         // +0x964 (2404)
    uint8_t m_nAlign965[3];                                           // +0x965..+0x968
    Vector m_vSolidPostTeleportClipPos;                               // +0x968 (2408)
    Vector m_vLocalPosition;                                          // +0x974 (2420)
    QAngle m_qLocalAngles;                                            // +0x980 (2432)
    uint32_t m_nAlign98C;                                             // +0x98c
};
static_assert(offsetof(C_PropVRTrackedObject, m_mClientTransform) == 0x8b0, "C_PropVRTrackedObject::m_mClientTransform");
static_assert(offsetof(C_PropVRTrackedObject, m_bIsTracking) == 0x908, "C_PropVRTrackedObject::m_bIsTracking");
static_assert(sizeof(C_PropVRTrackedObject) == 2448, "C_PropVRTrackedObject size");

class IVRHandSkeletonProxy {
public:
    virtual void vS00();
};

class C_PropVRHand : public C_PropVRTrackedObject, public IVRHandSkeletonProxy {
public:
    void ClientThink() override; // slot 126: client.dll:0x889a00
    void OnModelChanged() override; // slot 209 (+0x688): client.dll:0x88a140
    void UpdateHandAttachments() override; // slot 271 (+0x878): client.dll:0x88a4f0
    void UpdateHandAttachments(const Vector& vecOrigin, const QAngle& angles, float flScale);
    VRMatrix3x4_t GetOriginTransform();
    virtual void StorePhysicallyConstrainedTransform(); // slot 274 (+0x890), client.dll:0x88a310; guess: name (client counterpart of server.dll:0x91ceb0)
    virtual void v275(); virtual void v276();
    // slot 277 (+0x8a8) client.dll:0x074440 (false); guess: name and arguments. The value remapper asks with (1, 0) whether the hand
    // uses it (client.dll:0x8795f4)
    virtual bool IsInputHeld(int nInput, int nArg);
    virtual Vector GetUseForwardVector(); // slot 278 (+0x8b0) client.dll:0x889c90
    virtual Vector GetUseOrigin();       // slot 279 (+0x8b8) client.dll:0x889d80 guess: name; the last column of m_matUseTransform
    virtual QAngle GetUseAngles();       // slot 280 (+0x8c0) client.dll:0x889e60 guess: name
    virtual VRMatrix3x4_t GetHoldTransform(bool bUseTrackedTransform); // slot 281 (+0x8c8) client.dll:0x889f20 guess: name; str "vr_controller_hold"
    virtual VRMatrix3x4_t GetHoverTransform(); // slot 282 (+0x8d0) client.dll:0x88a090 guess: name; str "vr_controller_gg_hold"

    void* m_pHandSkeletonState;                  // +0x998
    int32_t m_nHandSkeletonFlags;                // +0x9a0
    Vector m_vHandSkeletonOrigin;                // +0x9a4
    QAngle m_qHandSkeletonAngles;                // +0x9b0
    int32_t m_nHandBoneCacheLo;                  // +0x9bc
    int32_t m_nHandBoneCacheHi;                  // +0x9c0
    Vector m_vHandSkeletonVelocity;              // +0x9c4
    CBaseHandle m_hActiveHandAttachment;         // +0x9d0 (2512)
    CBaseHandle m_hHMDAvatar;                    // +0x9d4 (2516)
    bool m_bVrSkeletonActive;                    // +0x9d8 (2520)
    uint8_t m_nAlign9D9[3];                      // +0x9d9..+0x9dc
    int32_t m_nVrBoneCount;                      // +0x9dc (2524)
    uint32_t m_unVrCompressedBoneTransformsSize; // +0x9e0 (2528)
    uint8_t m_vrCompressedBoneTransforms[0x424]; // +0x9e4..+0xe08 (schema array span)
    CVRUtlVector<CBaseHandle> m_hAttachments;    // +0xe08 (3592)
    bool m_bInitialized;                         // +0xe20 (3616)
    bool m_bIsInView;                            // +0xe21 (3617)
    uint8_t m_nAlignE22[2];                      // +0xe22..+0xe24
    int32_t m_nHandID;                           // +0xe24 (3620)
    float m_flTriggerAnalogValue;                // +0xe28 (3624)
    float m_flGripAnalogValue;                   // +0xe2c (3628)
    float m_flFinger0;                           // +0xe30 (3632)
    float m_flFinger1;                           // +0xe34 (3636)
    float m_flFinger2;                           // +0xe38 (3640)
    float m_flFinger3;                           // +0xe3c (3644)
    float m_flFinger4;                           // +0xe40 (3648)
    float m_flFingerSplay0;                      // +0xe44 (3652)
    float m_flFingerSplay1;                      // +0xe48 (3656)
    float m_flFingerSplay2;                      // +0xe4c (3660)
    float m_flFingerSplay3;                      // +0xe50 (3664)
    float m_flTrackpadAnalogValueX;              // +0xe54 (3668)
    float m_flTrackpadAnalogValueY;              // +0xe58 (3672)
    float m_flJoystickAnalogValueX;              // +0xe5c (3676)
    float m_flJoystickAnalogValueY;              // +0xe60 (3680)
    bool m_bCanPerformUse;                       // +0xe64 (3684)
    bool m_bTipTransformInitialized;             // +0xe65 (3685)
    uint8_t m_nAlignE66[2];                      // +0xe66..+0xe68
    Vector m_localTipOrigin;                     // +0xe68 (3688)
    QAngle m_localTipAngles;                     // +0xe74 (3700)
    float m_flHapticPulseTime;                   // +0xe80 (3712)
    int16_t m_nHapticPulseInterval;              // +0xe84 (3716); read as a word (client.dll:0x889a00)
    uint16_t m_nAlignE86;                        // +0xe86
    uint8_t m_InteractionMgr[0xe0];              // +0xe88..+0xf68 (schema m_InteractionMgr span)
    VRMatrix3x4_t m_matUseTransform;             // +0xf68 (3944)
    uint8_t m_nAttachUseIndex;                   // +0xf98 (3992)
    uint8_t m_nAlignF99[3];                      // +0xf99..+0xf9c
    VRMatrix3x4_t m_matHoldTransform;            // +0xf9c (3996)
    uint8_t m_nAttachHoldIndex;                  // +0xfcc (4044)
    uint8_t m_nAlignFCD[3];                      // +0xfcd..+0xfd0
    VRMatrix3x4_t m_matHoverTransform;           // +0xfd0 (4048)
    uint8_t m_nAttachHoverIndex;                 // +0x1000 (4096)
    uint8_t m_nAttachOriginIndex;                // +0x1001 (4097)
    uint8_t m_nAlign1002[2];                     // +0x1002..+0x1004
    int32_t m_LiteralHandType;                   // +0x1004 (4100): 0 left, 1 right (client.dll:0x7a497e)
    uint8_t m_Opaque1008[0x30];                  // +0x1008..+0x1038 // RULE-EXCEPTION: filler-member, rest of the schema span, no reader known
    bool m_bAttachedToTrackedBody;               // +0x1038 (4152)
    bool m_bWaitingToAttach;                     // +0x1039 (4153)
    uint8_t m_nAlign103A[6];                     // +0x103a..+0x1040
    void* m_pCachedRenderModelData;              // +0x1040

    CVRSceneNodeView* SceneNodeView() const {
        return static_cast<CVRSceneNodeView*>(static_cast<void*>(m_pGameSceneNode));
    }

    void OnDataChanged(int32_t nUpdateType);
    bool ShouldShowHand();
};
static_assert(offsetof(C_PropVRHand, m_hAttachments) == 0xe08, "C_PropVRHand::m_hAttachments");
static_assert(offsetof(C_PropVRHand, m_matUseTransform) == 0xf68, "C_PropVRHand::m_matUseTransform");
static_assert(offsetof(C_PropVRHand, m_nAttachUseIndex) == 0xf98, "C_PropVRHand::m_nAttachUseIndex");
static_assert(offsetof(C_PropVRHand, m_pCachedRenderModelData) == 0x1040, "C_PropVRHand::m_pCachedRenderModelData");
static_assert(sizeof(C_PropVRHand) == 4168, "C_PropVRHand size");
