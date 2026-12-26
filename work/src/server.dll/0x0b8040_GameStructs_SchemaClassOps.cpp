// src: Source 2 game & engine schema structs (work/schemas/server.dll.json, work/schemas/client.dll.json)
// Reconstructs SchemaClassBindingOps<T> dispatchers across server.dll & client.dll. Zero filler arrays, zero /d2 flags.

#include <stddef.h>
#include <stdint.h>
#include <float.h>

#include "source2/server_fog.h"
#include "source2/schema_class_ops.h"

extern QAngle vec3_angle;

static inline void CopyVector(Vector& dst, const Vector& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

static inline void CopyQAngle(QAngle& dst, const QAngle& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

template <typename T, int DefaultBits>
struct SchemaNetFloatVar {
    SchemaNetFloatVar() : m_Value(DefaultBits == 0 ? 0.0f : -1.0f) {}
    SchemaNetFloatVar& operator=(const SchemaNetFloatVar& rhs) {
        if (rhs.m_Value != m_Value) m_Value = rhs.m_Value;
        return *this;
    }
    float m_Value;
};

struct SchemaHandleVar {
    SchemaHandleVar() : m_Index(-1) {}
    int32_t m_Index;
};

// --- Shared server.dll + client.dll structs ---

struct DACBoardPosition_t {
    DACBoardPosition_t() : x(0), y(0) {}
    uint32_t x;
    uint32_t y;
};
static_assert(sizeof(DACBoardPosition_t) == 8, "DACBoardPosition_t");

struct TierChancePerHeroRank {
    float flHeroTierChance[5];
};
static_assert(sizeof(TierChancePerHeroRank) == 20, "TierChancePerHeroRank");

struct DACBoardBuddyState {
    DACBoardBuddyState() {
        m_vPos.y = 0.0f;
        m_vPos.z = 0.0f;
        m_vPos.x = 0.0f;
        CopyQAngle(m_aAngle, vec3_angle);
    }
    DACBoardBuddyState& operator=(const DACBoardBuddyState& rhs) {
        CopyVector(m_vPos, rhs.m_vPos);
        CopyQAngle(m_aAngle, rhs.m_aAngle);
        return *this;
    }
    Vector m_vPos;
    QAngle m_aAngle;
};
static_assert(sizeof(DACBoardBuddyState) == 24, "DACBoardBuddyState");

struct CEnvWindShared {
    struct WindAveEvent_t {
        float m_flStartWindSpeed;
        float m_flAveWindSpeed;
    };
    struct WindVariationEvent_t {
        float m_flWindAngleVariation;
        float m_flWindSpeedVariation;
    };
};
struct C_CEnvWindShared {
    struct WindAveEvent_t {
        float m_flStartWindSpeed;
        float m_flAveWindSpeed;
    };
    struct WindVariationEvent_t {
        float m_flWindAngleVariation;
        float m_flWindSpeedVariation;
    };
};

struct ragdollelement_t {
    ragdollelement_t& operator=(const ragdollelement_t& rhs) {
        CopyVector(originParentSpace, rhs.originParentSpace);
        m_pParentMatrix0 = rhs.m_pParentMatrix0;
        m_pParentMatrix1 = rhs.m_pParentMatrix1;
        parentIndex = rhs.parentIndex;
        m_flRadius = rhs.m_flRadius;
        return *this;
    }
    Vector originParentSpace;
    int32_t m_nAlign0C;
    void* m_pParentMatrix0;
    void* m_pParentMatrix1;
    int32_t parentIndex;
    float m_flRadius;
};
static_assert(sizeof(ragdollelement_t) == 40, "ragdollelement_t");

struct CSimpleSimTimer {
    CSimpleSimTimer() : m_next(-1.0f) {}
    float m_next;
};
static_assert(sizeof(CSimpleSimTimer) == 4, "CSimpleSimTimer");

struct CSimTimer : CSimpleSimTimer {
    CSimTimer() {
        m_interval = 0.0f;
        m_next = -1.0f;
    }
    float m_interval;
};
static_assert(sizeof(CSimTimer) == 8, "CSimTimer");

struct CStopwatchBase : CSimpleSimTimer {
    virtual void* GetSchemaBinding();
    CStopwatchBase() : m_fIsRunning(false) {}
    bool m_fIsRunning;
};
static_assert(sizeof(CStopwatchBase) == 16, "CStopwatchBase");

struct CStopwatch : CStopwatchBase {
    CStopwatch() : m_interval(0.0f) {}
    float m_interval;
};
static_assert(sizeof(CStopwatch) == 24, "CStopwatch");

struct CPhysicsComponent {};

struct AABB_t {
    AABB_t& operator=(const AABB_t& rhs) {
        CopyVector(m_vMinBounds, rhs.m_vMinBounds);
        CopyVector(m_vMaxBounds, rhs.m_vMaxBounds);
        return *this;
    }
    Vector m_vMinBounds;
    Vector m_vMaxBounds;
};
static_assert(sizeof(AABB_t) == 24, "AABB_t");

struct constraint_breakableparams_t {
    float strength;
    float forceLimit;
    float torqueLimit;
    float bodyMassScale[2];
    int32_t isActive;
};
static_assert(sizeof(constraint_breakableparams_t) == 24, "constraint_breakableparams_t");

struct constraint_axislimit_t {
    float flMinRotation;
    float flMaxRotation;
    float flMotorTargetAngSpeed;
    float flMotorMaxTorque;
};
static_assert(sizeof(constraint_axislimit_t) == 16, "constraint_axislimit_t");

#pragma pack(push, 1)
struct ResponseFollowup {
    ResponseFollowup()
        : followup_concept(nullptr)
        , followup_contexts(nullptr)
        , followup_delay(0.0f)
        , followup_target(nullptr)
        , followup_entityiotarget(nullptr)
        , followup_entityioinput(nullptr)
        , followup_entityiodelay(0.0f)
        , bFired(false) {}
    const char* followup_concept;
    const char* followup_contexts;
    float followup_delay;
    const char* followup_target;
    const char* followup_entityiotarget;
    const char* followup_entityioinput;
    float followup_entityiodelay;
    bool bFired;
};
#pragma pack(pop)
static_assert(sizeof(ResponseFollowup) == 49, "ResponseFollowup");

struct HandHistoryInfo_t {
    // forceinline: shipped server.dll:0x91d610 & client.dll:0x88aa40 inline ctor in both case 2 and case 4
    __forceinline HandHistoryInfo_t() {
        CopyVector(m_vVelocity, vec3_origin);
        CopyVector(m_vFilteredVelocity, vec3_origin);
        CopyVector(m_vPosition, vec3_origin);
        m_flSampleTime = 0.0f;
    }
    HandHistoryInfo_t& operator=(const HandHistoryInfo_t& rhs) {
        CopyVector(m_vVelocity, rhs.m_vVelocity);
        CopyVector(m_vFilteredVelocity, rhs.m_vFilteredVelocity);
        CopyVector(m_vFilteredThrowVel, rhs.m_vFilteredThrowVel);
        CopyVector(m_vPosition, rhs.m_vPosition);
        m_flSampleTime = rhs.m_flSampleTime;
        return *this;
    }
    Vector m_vVelocity;
    Vector m_vFilteredVelocity;
    Vector m_vFilteredThrowVel;
    Vector m_vPosition;
    float m_flSampleTime;
};
static_assert(sizeof(HandHistoryInfo_t) == 52, "HandHistoryInfo_t");

// --- Server-only structs ---

struct dynpitchvol_base_t {
    int32_t preset;
    int32_t pitchrun;
    int32_t pitchstart;
    int32_t spinup;
    int32_t spindown;
    int32_t volrun;
    int32_t volstart;
    int32_t fadein;
    int32_t fadeout;
    int32_t lfotype;
    int32_t lforate;
    int32_t lfomodpitch;
    int32_t lfomodvol;
    int32_t cspinup;
    int32_t cspincount;
    int32_t pitch;
    int32_t spinupsav;
    int32_t spindownsav;
    int32_t pitchfrac;
    int32_t vol;
    int32_t fadeinsav;
    int32_t fadeoutsav;
    int32_t volfrac;
    int32_t lfofrac;
    int32_t lfomult;
};
static_assert(sizeof(dynpitchvol_base_t) == 100, "dynpitchvol_base_t");

struct dynpitchvol_t : dynpitchvol_base_t {};
static_assert(sizeof(dynpitchvol_t) == 100, "dynpitchvol_t");

struct locksound_t {
    virtual void* GetSchemaBinding();
    locksound_t()
        : sLockedSound(0)
        , sLockedSentence(0)
        , sUnlockedSound(0)
        , sUnlockedSentence(0) {}
    uint64_t sLockedSound;
    uint64_t sLockedSentence;
    uint64_t sUnlockedSound;
    uint64_t sUnlockedSentence;
    int32_t iLockedSentence;
    int32_t iUnlockedSentence;
    float flwaitSound;
    float flwaitSentence;
    uint8_t bEOFLocked;
    uint8_t bEOFUnlocked;
};
static_assert(sizeof(locksound_t) == 64, "locksound_t");

struct VelocitySampler {
    VelocitySampler& operator=(const VelocitySampler& rhs) {
        CopyVector(m_prevSample, rhs.m_prevSample);
        m_fPrevSampleTime = rhs.m_fPrevSampleTime;
        m_fIdealSampleRate = rhs.m_fIdealSampleRate;
        return *this;
    }
    Vector m_prevSample;
    float m_fPrevSampleTime;
    float m_fIdealSampleRate;
};
static_assert(sizeof(VelocitySampler) == 20, "VelocitySampler");

struct IBotController {
    virtual void* GetSchemaBinding();
};
struct IPlayerInfo {
    virtual void* GetPlayerInfoVFunc();
};
struct CPlayerInfo : IBotController, IPlayerInfo {
    CPlayerInfo() : m_pParent(nullptr) {}
    ~CPlayerInfo() {}
    void* m_pParent;
};
static_assert(sizeof(CPlayerInfo) == 24, "CPlayerInfo");

struct ClusteredDistributionParams_t {
    ClusteredDistributionParams_t() : m_flClusterCoverageFraction(0.0f), m_flClusterArea(0.0f) {}
    float m_flClusterCoverageFraction;
    float m_flClusterArea;
};
static_assert(sizeof(ClusteredDistributionParams_t) == 8, "ClusteredDistributionParams_t");

struct CPlayerState {
    virtual void* GetSchemaBinding();
    virtual ~CPlayerState();
    CPlayerState() {
        netname = 0;
        fixangle = 0;
        anglechange.x = 0.0f;
        anglechange.y = 0.0f;
        anglechange.z = 0.0f;
        hltv = false;
        frags = 0;
        deaths = 0;
    }
    CPlayerState& operator=(const CPlayerState& rhs) {
        deadflag = rhs.deadflag;
        hltv = rhs.hltv;
        CopyQAngle(v_angle, rhs.v_angle);
        netname = rhs.netname;
        fixangle = rhs.fixangle;
        CopyQAngle(anglechange, rhs.anglechange);
        frags = rhs.frags;
        deaths = rhs.deaths;
        return *this;
    }
    bool deadflag;
    bool hltv;
    QAngle v_angle;
    uint64_t netname;
    uint32_t fixangle;
    QAngle anglechange;
    uint32_t frags;
    uint32_t deaths;
};
static_assert(sizeof(CPlayerState) == 56, "CPlayerState");

struct AIHullFlags_t {
    AIHullFlags_t()
        : m_bHull_Human(false)
        , m_bHull_SmallCentered(false)
        , m_bHull_WideHuman(false)
        , m_bHull_Tiny(false)
        , m_bHull_Medium(false)
        , m_bHull_TinyCentered(false)
        , m_bHull_Large(false)
        , m_bHull_LargeCentered(false)
        , m_bHull_MediumTall(false) {}
    bool m_bHull_Human;
    bool m_bHull_SmallCentered;
    bool m_bHull_WideHuman;
    bool m_bHull_Tiny;
    bool m_bHull_Medium;
    bool m_bHull_TinyCentered;
    bool m_bHull_Large;
    bool m_bHull_LargeCentered;
    bool m_bHull_MediumTall;
};
static_assert(sizeof(AIHullFlags_t) == 9, "AIHullFlags_t");

struct CAI_MoveMonitor {
    CAI_MoveMonitor() : m_vMark{0.0f, 0.0f, 0.0f}, m_flMarkTolerance(-1.0f) {}
    CAI_MoveMonitor& operator=(const CAI_MoveMonitor& rhs) {
        CopyVector(m_vMark, rhs.m_vMark);
        m_flMarkTolerance = rhs.m_flMarkTolerance;
        return *this;
    }
    Vector m_vMark;
    float m_flMarkTolerance;
};
static_assert(sizeof(CAI_MoveMonitor) == 16, "CAI_MoveMonitor");

struct CPhysicsShake {
    virtual void ApplyForce();
    virtual void* GetSchemaBinding();
    CPhysicsShake& operator=(const CPhysicsShake& rhs) {
        CopyVector(m_force, rhs.m_force);
        return *this;
    }
    Vector m_force;
};
static_assert(sizeof(CPhysicsShake) == 24, "CPhysicsShake");

struct CConstantForceController {
    virtual void ApplyForce();
    virtual void* GetSchemaBinding();
    CConstantForceController& operator=(const CConstantForceController& rhs) {
        m_nAlign08 = rhs.m_nAlign08;
        CopyVector(m_linear, rhs.m_linear);
        CopyQAngle(m_angular, rhs.m_angular);
        CopyVector(m_linearSave, rhs.m_linearSave);
        CopyQAngle(m_angularSave, rhs.m_angularSave);
        return *this;
    }
    int32_t m_nAlign08;
    Vector m_linear;
    QAngle m_angular;
    Vector m_linearSave;
    QAngle m_angularSave;
};
static_assert(sizeof(CConstantForceController) == 64, "CConstantForceController");

struct Extent {
    Extent() : lo{FLT_MAX, FLT_MAX, FLT_MAX}, hi{-FLT_MAX, -FLT_MAX, -FLT_MAX} {}
    Extent& operator=(const Extent& rhs) {
        CopyVector(lo, rhs.lo);
        CopyVector(hi, rhs.hi);
        return *this;
    }
    Vector lo;
    Vector hi;
};
static_assert(sizeof(Extent) == 24, "Extent");

// --- Client-only structs ---

struct TimedEvent {
    TimedEvent() : m_TimeBetweenEvents(-1.0f), m_fNextEvent(0.0f) {}
    float m_TimeBetweenEvents;
    float m_fNextEvent;
};
static_assert(sizeof(TimedEvent) == 8, "TimedEvent");

struct IntervalTimer {
    virtual void* GetSchemaBinding();
    SchemaNetFloatVar<IntervalTimer, -1> m_timestamp;
};
static_assert(sizeof(IntervalTimer) == 16, "IntervalTimer");

struct CountdownTimer {
    virtual void* GetSchemaBinding();
    CountdownTimer& operator=(const CountdownTimer& rhs) {
        m_timestamp = rhs.m_timestamp;
        m_duration = rhs.m_duration;
        return *this;
    }
    SchemaNetFloatVar<CountdownTimer, 0> m_duration;
    SchemaNetFloatVar<CountdownTimer, -1> m_timestamp;
};
static_assert(sizeof(CountdownTimer) == 16, "CountdownTimer");

struct JiggleData {
    JiggleData& operator=(const JiggleData& rhs) {
        bone = rhs.bone;
        id = rhs.id;
        lastUpdate = rhs.lastUpdate;
        CopyVector(basePos, rhs.basePos);
        CopyVector(baseLastPos, rhs.baseLastPos);
        CopyVector(baseVel, rhs.baseVel);
        CopyVector(baseAccel, rhs.baseAccel);
        CopyVector(tipPos, rhs.tipPos);
        CopyVector(tipVel, rhs.tipVel);
        CopyVector(tipAccel, rhs.tipAccel);
        return *this;
    }
    int32_t bone;
    int32_t id;
    float lastUpdate;
    Vector basePos;
    Vector baseLastPos;
    Vector baseVel;
    Vector baseAccel;
    Vector tipPos;
    Vector tipVel;
    Vector tipAccel;
};
static_assert(sizeof(JiggleData) == 96, "JiggleData");

struct C_EconEntity_Schema {
    struct AttachedModelData_t {
        void* m_hModel;
        int64_t m_iModelDisplayFlags;
    };
};
static_assert(sizeof(C_EconEntity_Schema::AttachedModelData_t) == 16, "AttachedModelData_t");

struct TonemapParameters_t {
    virtual void* GetSchemaBinding();
    TonemapParameters_t()
        : m_flAutoExposureMin(-1.0f)
        , m_flAutoExposureMax(-1.0f)
        , m_flExposureCompensationScalar(1.0f)
        , m_flTonemapPercentTarget(-1.0f)
        , m_flTonemapPercentBrightPixels(-1.0f)
        , m_flTonemapMinAvgLum(-1.0f)
        , m_flRate(-1.0f)
        , m_flAccelerateExposureDown(-1.0f) {}
    TonemapParameters_t& operator=(const TonemapParameters_t& rhs) {
        if (rhs.m_flAutoExposureMin != m_flAutoExposureMin) m_flAutoExposureMin = rhs.m_flAutoExposureMin;
        if (rhs.m_flAutoExposureMax != m_flAutoExposureMax) m_flAutoExposureMax = rhs.m_flAutoExposureMax;
        if (rhs.m_flExposureCompensationScalar != m_flExposureCompensationScalar) m_flExposureCompensationScalar = rhs.m_flExposureCompensationScalar;
        if (rhs.m_flTonemapPercentTarget != m_flTonemapPercentTarget) m_flTonemapPercentTarget = rhs.m_flTonemapPercentTarget;
        if (rhs.m_flTonemapPercentBrightPixels != m_flTonemapPercentBrightPixels) m_flTonemapPercentBrightPixels = rhs.m_flTonemapPercentBrightPixels;
        if (rhs.m_flTonemapMinAvgLum != m_flTonemapMinAvgLum) m_flTonemapMinAvgLum = rhs.m_flTonemapMinAvgLum;
        if (rhs.m_flRate != m_flRate) m_flRate = rhs.m_flRate;
        if (rhs.m_flAccelerateExposureDown != m_flAccelerateExposureDown) m_flAccelerateExposureDown = rhs.m_flAccelerateExposureDown;
        return *this;
    }
    float m_flAutoExposureMin;
    float m_flAutoExposureMax;
    float m_flExposureCompensationScalar;
    float m_flTonemapPercentTarget;
    float m_flTonemapPercentBrightPixels;
    float m_flTonemapMinAvgLum;
    float m_flRate;
    float m_flAccelerateExposureDown;
};
static_assert(sizeof(TonemapParameters_t) == 40, "TonemapParameters_t");

// --- Entity2 structs ---

struct EntOutput_t {
    void* m_pActions;
    void* m_pOwner;
};
static_assert(sizeof(EntOutput_t) == 16, "EntOutput_t");

struct EntComponentInfo_t {
    EntComponentInfo_t()
        : m_pField38(nullptr)
        , m_nField40(9)
        , m_pField48(nullptr)
        , m_pField50(nullptr)
        , m_pField58(nullptr)
        , m_pField60(nullptr) {}
    uint64_t m_id[2];
    const char* m_pName;
    const char* m_pCPPClassname;
    void* m_pNetworkDataReferencedDescription;
    void* m_pNetworkDataReferencedPtrPropDescription;
    int32_t m_nRuntimeIndex;
    uint32_t m_nFlags;
    void* m_pField38;
    uint64_t m_nField40;
    void* m_pField48;
    void* m_pField50;
    void* m_pField58;
    void* m_pField60;
    void* m_pField68;
    void* m_pBaseClassComponentHelper;
};
static_assert(sizeof(EntComponentInfo_t) == 120, "EntComponentInfo_t");

struct EntInput_t {
    EntInput_t() {
        m_pField00 = nullptr;
        m_nField08 = 0;
        m_pField10 = nullptr;
        m_pField28 = nullptr;
        m_pField18 = nullptr;
        m_pField20 = nullptr;
    }
    EntInput_t& operator=(const EntInput_t& rhs) {
        m_pField00 = rhs.m_pField00;
        m_nField08 = rhs.m_nField08;
        m_pField10 = rhs.m_pField10;
        m_pField20 = rhs.m_pField20;
        m_pField18 = rhs.m_pField18;
        m_pField28 = rhs.m_pField28;
        return *this;
    }
    void* m_pField00;
    int32_t m_nField08;
    void* m_pField10;
    void* m_pField18;
    void* m_pField20;
    void* m_pField28;
};
static_assert(sizeof(EntInput_t) == 48, "EntInput_t");

// CVariantDefaultAllocator: the real class (source2/variant.h, seen through the entity headers) since 2026-11-29.

#define INST_OPS(T) template void* SchemaClassBindingOps<T>(int, void*, const void*)
#define INST_POLY(T) template void* SchemaClassBindingOpsPoly<T>(int, void*, const void*)
#define INST_POLY_NC(T) template void* SchemaClassBindingOpsPolyNullCheck<T>(int, void*, const void*)
#define INST_POLY_VD(T) template void* SchemaClassBindingOpsPolyVirtualDtor<T>(int, void*, const void*)
#define INST_ENT2(T) template void* SchemaClassBindingOpsEntity2<T>(int, void*, const void*)

INST_OPS(DACBoardPosition_t);
INST_OPS(TierChancePerHeroRank);
INST_OPS(DACBoardBuddyState);
INST_OPS(CEnvWindShared::WindAveEvent_t);
INST_OPS(CEnvWindShared::WindVariationEvent_t);
INST_OPS(C_CEnvWindShared::WindAveEvent_t);
INST_OPS(C_CEnvWindShared::WindVariationEvent_t);
INST_OPS(ragdollelement_t);
INST_OPS(CSimpleSimTimer);
INST_OPS(CSimTimer);
INST_POLY(CStopwatchBase);
INST_POLY(CStopwatch);
INST_OPS(CPhysicsComponent);
INST_OPS(AABB_t);
INST_OPS(constraint_breakableparams_t);
INST_OPS(constraint_axislimit_t);
INST_OPS(ChangeAccessorFieldPathIndex_t);
INST_OPS(ResponseFollowup);
INST_OPS(HandHistoryInfo_t);
INST_OPS(dynpitchvol_base_t);
INST_OPS(dynpitchvol_t);
INST_POLY(locksound_t);
INST_OPS(VelocitySampler);
INST_POLY_NC(CPlayerInfo);
INST_OPS(ClusteredDistributionParams_t);
INST_POLY_VD(CPlayerState);
INST_OPS(AIHullFlags_t);
INST_OPS(CAI_MoveMonitor);
INST_POLY(CPhysicsShake);
INST_POLY(CConstantForceController);
INST_ENT2(Extent);
INST_OPS(TimedEvent);
INST_POLY(IntervalTimer);
INST_POLY(CountdownTimer);
INST_OPS(JiggleData);
INST_OPS(C_EconEntity_Schema::AttachedModelData_t);
INST_OPS(TonemapParameters_t);
INST_ENT2(EntOutput_t);
INST_ENT2(EntComponentInfo_t);
INST_ENT2(EntInput_t);
INST_ENT2(CVariantDefaultAllocator);
