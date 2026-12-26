// src: RTTI + schema (server.dll legacy src=None ClassOpsDispatch rebinds across 181 B..246 B families;
//      base ctors server.dll:0x7cfa00 CBaseEntity, 0x703570 CBaseModelEntity, 0x96f050 CBaseTrigger,
//      0x0c9360 CDAC_Ability; zero frozen-header edits, zero ODR via namespace ServerClassOps).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include <new>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

inline void* __CRTDECL operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }

enum ClassOp_t {
    CLASSOP_NEW = 2,
    CLASSOP_DELETE = 3,
    CLASSOP_PLACEMENT_NEW = 4,
    CLASSOP_DESTRUCT = 5,
    CLASSOP_RUN = 6,
};

// src: RTTI (.?AVCEntityIOOutput@@, schema sizeof 0x28, m_Value at +0x18).
class CEntityIOOutput {
public:
    virtual ~CEntityIOOutput();
    void* m_pActions;      // +0x08
    void* m_pOwner;        // +0x10
    uint64_t m_ValueData;  // +0x18 (schema: CEntityIOOutput::m_Value)
    uint32_t m_ValueType;  // +0x20
    uint32_t m_nPad24;     // +0x24
    CEntityIOOutput() {
        m_ValueType = 0;
        m_ValueData = 0;
    }
};
static_assert(sizeof(CEntityIOOutput) == 0x28, "CEntityIOOutput size");


struct ServerUtlVectorRaw {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAlloc;
    int32_t m_nGrow;
    ServerUtlVectorRaw() {
        m_Size = 0;
        m_pMemory = nullptr;
        m_nAlloc = 0;
        m_nGrow = 0;
    }
};
static_assert(sizeof(ServerUtlVectorRaw) == 0x18, "ServerUtlVectorRaw size");

namespace ServerClassOps {

class CServerBaseEntity {
public:
    CServerBaseEntity();
    virtual void* GetSchemaBinding();
    virtual ~CServerBaseEntity();
    uint8_t m_BaseEntityBody[0x440 - 0x08]; // RULE-EXCEPTION: filler-member, opaque server CBaseEntity state (sizeof 0x440)
};
static_assert(sizeof(CServerBaseEntity) == 0x440, "CServerBaseEntity size");

class CServerBaseModelEntity {
public:
    CServerBaseModelEntity();
    virtual void* GetSchemaBinding();
    virtual ~CServerBaseModelEntity();
    uint8_t m_BaseModelBody[0x638 - 0x08]; // RULE-EXCEPTION: filler-member, opaque server CBaseModelEntity state (sizeof 0x638)
};
static_assert(sizeof(CServerBaseModelEntity) == 0x638, "CServerBaseModelEntity size");

class CServerBaseTrigger {
public:
    CServerBaseTrigger();
    virtual void* GetSchemaBinding();
    virtual ~CServerBaseTrigger();
    uint8_t m_BaseTriggerBody[0x7e0 - 0x08]; // RULE-EXCEPTION: filler-member, opaque server CBaseTrigger state (sizeof 0x7e0)
};
static_assert(sizeof(CServerBaseTrigger) == 0x7e0, "CServerBaseTrigger size");

class CServerDACAbility {
public:
    CServerDACAbility();
    virtual void* GetSchemaBinding();
    virtual ~CServerDACAbility();
    uint8_t m_AbilityBody[0x538 - 0x08]; // RULE-EXCEPTION: filler-member, opaque server CDAC_Ability state (sizeof 0x538)
};
static_assert(sizeof(CServerDACAbility) == 0x538, "CServerDACAbility size");

class CServerBaseFilter : public CServerBaseEntity {
public:
    bool m_bNegated;         // +0x440 (schema: CBaseFilter::m_bNegated)
    CEntityIOOutput m_OnPass; // +0x448 (schema: CBaseFilter::m_OnPass)
    CEntityIOOutput m_OnFail; // +0x470 (schema: CBaseFilter::m_OnFail)
    // noinline: force-inline base filter ctor into derived ClassOpsDispatch
    __forceinline CServerBaseFilter() {}
};
static_assert(offsetof(CServerBaseFilter, m_OnPass) == 0x448, "CServerBaseFilter::m_OnPass");
static_assert(offsetof(CServerBaseFilter, m_OnFail) == 0x470, "CServerBaseFilter::m_OnFail");
static_assert(sizeof(CServerBaseFilter) == 0x498, "CServerBaseFilter size");

class CServerMarkupVolume : public CServerBaseModelEntity {
public:
    bool m_bEnabled; // +0x638 (schema: CMarkupVolume::m_bEnabled)
    // noinline: force-inline base markup volume ctor into derived ClassOpsDispatch
    __forceinline CServerMarkupVolume() : m_bEnabled(true) {}
};

class CServerMarkupVolumeTagged : public CServerMarkupVolume {
public:
    ServerUtlVectorRaw m_GroupNames;      // +0x640 (opaque CUtlVector)
    ServerUtlVectorRaw m_Tags;            // +0x658 (opaque CUtlVector)
    bool m_bIsGroup;                      // +0x670 (schema: CMarkupVolumeTagged::m_bIsGroup)
    bool m_bGroupByPrefab;                // +0x671 (schema: CMarkupVolumeTagged::m_bGroupByPrefab)
    bool m_bGroupByVolume;                // +0x672 (schema: CMarkupVolumeTagged::m_bGroupByVolume)
    bool m_bGroupOtherGroups;             // +0x673 (schema: CMarkupVolumeTagged::m_bGroupOtherGroups)
    bool m_bIsInGroup;                    // +0x674 (schema: CMarkupVolumeTagged::m_bIsInGroup)
    // noinline: force-inline base markup volume ctor into derived ClassOpsDispatch
    __forceinline CServerMarkupVolumeTagged() {
        m_bIsGroup = false;
        m_bGroupByPrefab = false;
        m_bGroupByVolume = false;
        m_bIsInGroup = false;
    }
};
static_assert(offsetof(CServerMarkupVolumeTagged, m_bIsGroup) == 0x670, "CServerMarkupVolumeTagged::m_bIsGroup");
static_assert(sizeof(CServerMarkupVolumeTagged) == 0x678, "CServerMarkupVolumeTagged size");

class CServerPhysConstraint : public CServerBaseEntity {
public:
    void* m_pConstraintObj;     // +0x440
    const char* m_nameAttach1;  // +0x448 (schema: CPhysConstraint::m_nameAttach1)
    const char* m_nameAttach2;  // +0x450 (schema: CPhysConstraint::m_nameAttach2)
    const char* m_breakSound;   // +0x458 (schema: CPhysConstraint::m_breakSound)
    float m_forceLimit;         // +0x460 (schema: CPhysConstraint::m_forceLimit)
    float m_torqueLimit;        // +0x464 (schema: CPhysConstraint::m_torqueLimit)
    uint32_t m_teleportTick;    // +0x468 (schema: CPhysConstraint::m_teleportTick)
    float m_minTeleportDistance;// +0x46c (schema: CPhysConstraint::m_minTeleportDistance)
    CEntityIOOutput m_OnBreak;  // +0x470 (schema: CPhysConstraint::m_OnBreak)
    // noinline: force-inline base constraint ctor into derived ClassOpsDispatch
    __forceinline CServerPhysConstraint()
        : m_breakSound(nullptr)
    {
        m_nameAttach1 = nullptr;
        m_nameAttach2 = nullptr;
        m_forceLimit = 0.0f;
        m_torqueLimit = 0.0f;
        m_teleportTick = 0xFFFFFFFFu;
        m_minTeleportDistance = 0.0f;
    }
};
static_assert(offsetof(CServerPhysConstraint, m_OnBreak) == 0x470, "CServerPhysConstraint::m_OnBreak");
static_assert(sizeof(CServerPhysConstraint) == 0x498, "CServerPhysConstraint size");


class CServerDACItem : public CServerDACAbility {
public:
    int32_t m_nItemState;          // +0x538
    int32_t m_nTeamNumber;         // +0x53c (schema: CDAC_Item::m_nTeamNumber)
    ServerUtlVectorRaw m_ItemVec0; // +0x540
    ServerUtlVectorRaw m_ItemVec1; // +0x558
    uint64_t m_ItemTail;           // +0x570
    // noinline: force-inline base DAC item ctor into derived ClassOpsDispatch
    __forceinline CServerDACItem() : m_nItemState(0) {}
};
static_assert(sizeof(CServerDACItem) == 0x578, "CServerDACItem size");

} // namespace ServerClassOps

class CEnvDetailController;
extern CEnvDetailController* g_pDetailController;

// --- 181 B (2) ---
class CFuncOccluder : public ServerClassOps::CServerBaseModelEntity {
public:
    bool m_bStartDisabled; // +0x638
    uint8_t m_PadTail[7];  // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x640)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFuncOccluder() { m_bStartDisabled = false; }
    virtual void* GetSchemaBinding() override;
    virtual ~CFuncOccluder() override;
};
static_assert(sizeof(CFuncOccluder) == 0x640, "CFuncOccluder size");

class CMarkupVolume : public ServerClassOps::CServerBaseModelEntity {
public:
    bool m_bEnabled;      // +0x638
    uint8_t m_PadTail[7]; // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x640)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CMarkupVolume() { m_bEnabled = true; }
    virtual void* GetSchemaBinding() override;
    virtual ~CMarkupVolume() override;
};
static_assert(sizeof(CMarkupVolume) == 0x640, "CMarkupVolume size");

// --- 182 B (2) ---
class CSpotlightEnd : public ServerClassOps::CServerBaseModelEntity {
public:
    float m_flLightScale;    // +0x638
    float m_Radius;          // +0x63c
    float m_vSpotlightDir[3];// +0x640
    float m_vSpotlightOrg[3];// +0x64c
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CSpotlightEnd() { m_flLightScale = 0.0f; m_Radius = 0.0f; }
    virtual void* GetSchemaBinding() override;
    virtual ~CSpotlightEnd() override;
};
static_assert(sizeof(CSpotlightEnd) == 0x658, "CSpotlightEnd size");

class CFunc_LOD : public ServerClassOps::CServerBaseModelEntity {
public:
    int32_t m_nDisappearMinDist; // +0x638
    int32_t m_nDisappearMaxDist; // +0x63c
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFunc_LOD() { m_nDisappearMinDist = 0; m_nDisappearMaxDist = 0; }
    virtual void* GetSchemaBinding() override;
    virtual ~CFunc_LOD() override;
};
static_assert(sizeof(CFunc_LOD) == 0x640, "CFunc_LOD size");

// --- 184 B (3) ---
class CDAC_Ability_Enno_AirBrawl : public ServerClassOps::CServerDACAbility {
public:
    uint32_t nSearchFlags; // +0x538
    uint32_t m_Pad53c;     // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x540)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Enno_AirBrawl() { nSearchFlags = 0x00C00000u; }
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Enno_AirBrawl() override;
};
static_assert(sizeof(CDAC_Ability_Enno_AirBrawl) == 0x540, "CDAC_Ability_Enno_AirBrawl size");

class CFuncConveyor : public ServerClassOps::CServerBaseModelEntity {
public:
    uint64_t m_Unk638;       // +0x638 // RULE-EXCEPTION: filler-member, non-schema gap before m_vecMoveDir
    float m_vecMoveDir[3];   // +0x640
    float m_flConveyorSpeed; // +0x64c
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFuncConveyor() { m_flConveyorSpeed = 0.0f; }
    virtual void* GetSchemaBinding() override;
    virtual ~CFuncConveyor() override;
};
static_assert(sizeof(CFuncConveyor) == 0x650, "CFuncConveyor size");

class CInfoOverlayAccessor : public ServerClassOps::CServerBaseEntity {
public:
    int32_t m_iOverlayID; // +0x440
    int32_t m_Pad444;     // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x448)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CInfoOverlayAccessor() { m_iOverlayID = 0; }
    virtual void* GetSchemaBinding() override;
    virtual ~CInfoOverlayAccessor() override;
};
static_assert(sizeof(CInfoOverlayAccessor) == 0x448, "CInfoOverlayAccessor size");

// --- 185 B (13) ---
class CLight : public ServerClassOps::CServerBaseEntity {
public:
    int32_t m_iStyle;          // +0x440
    int32_t m_iDefaultStyle;   // +0x444
    const char* m_iszPattern;  // +0x448
    uint8_t m_iCurrentFade;    // +0x450
    uint8_t m_iTargetFade;     // +0x451
    uint8_t m_PadTail[6];      // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x458)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CLight() { m_iszPattern = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CLight() override;
};
static_assert(sizeof(CLight) == 0x458, "CLight size");

class CLightSpot : public CLight {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CLightSpot() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CLightSpot() override;
};
static_assert(sizeof(CLightSpot) == 0x458, "CLightSpot size");

class CLightSpotAlias_light_glspot : public CLight {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CLightSpotAlias_light_glspot() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CLightSpotAlias_light_glspot() override;
};
static_assert(sizeof(CLightSpotAlias_light_glspot) == 0x458, "CLightSpotAlias_light_glspot size");

class CLightDirectional : public CLight {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CLightDirectional() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CLightDirectional() override;
};
static_assert(sizeof(CLightDirectional) == 0x458, "CLightDirectional size");

class CPhysImpact : public ServerClassOps::CServerBaseEntity {
public:
    float m_damage;                    // +0x440
    float m_distance;                  // +0x444
    const char* m_directionEntityName; // +0x448
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CPhysImpact() { m_directionEntityName = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CPhysImpact() override;
};
static_assert(sizeof(CPhysImpact) == 0x450, "CPhysImpact size");

class CTriggerTeleport : public ServerClassOps::CServerBaseTrigger {
public:
    const char* m_iLandmark;   // +0x7e0
    bool m_bUseLandmarkAngles; // +0x7e8
    bool m_bMirrorPlayer;      // +0x7e9
    uint8_t m_PadTail[6];      // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x7f0)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CTriggerTeleport() { m_iLandmark = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CTriggerTeleport() override;
};
static_assert(sizeof(CTriggerTeleport) == 0x7f0, "CTriggerTeleport size");

class CInfoGameEventProxy : public ServerClassOps::CServerBaseEntity {
public:
    const char* m_iszEventName; // +0x440
    float m_flRange;            // +0x448
    uint32_t m_Pad44c;          // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x450)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CInfoGameEventProxy() { m_iszEventName = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CInfoGameEventProxy() override;
};
static_assert(sizeof(CInfoGameEventProxy) == 0x450, "CInfoGameEventProxy size");

class CDecal : public ServerClassOps::CServerBaseEntity {
public:
    int32_t m_nTexture;       // +0x440
    bool m_bLowPriority;      // +0x444
    const char* m_entityName; // +0x448
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDecal() { m_entityName = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CDecal() override;
};
static_assert(sizeof(CDecal) == 0x450, "CDecal size");

class CLogicGameEvent : public ServerClassOps::CServerBaseEntity {
public:
    const char* m_iszEventName; // +0x440
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CLogicGameEvent() { m_iszEventName = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CLogicGameEvent() override;
};
static_assert(sizeof(CLogicGameEvent) == 0x448, "CLogicGameEvent size");

class CPhysicsEntitySolver : public ServerClassOps::CServerBaseEntity {
public:
    uint32_t m_hMovingEntity;         // +0x440
    uint32_t m_hPhysicsBlocker;       // +0x444
    float m_separationDuration;       // +0x448
    float m_cancelTime;               // +0x44c
    int32_t m_savedCollisionGroup;    // +0x450
    uint32_t m_Pad454;                // +0x454 // RULE-EXCEPTION: filler-member, alignment gap before uint64 mask
    uint64_t m_savedInteractsAsMask;  // +0x458
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CPhysicsEntitySolver() { m_hMovingEntity = 0xFFFFFFFFu; m_hPhysicsBlocker = 0xFFFFFFFFu; }
    virtual void* GetSchemaBinding() override;
    virtual ~CPhysicsEntitySolver() override;
};
static_assert(sizeof(CPhysicsEntitySolver) == 0x460, "CPhysicsEntitySolver size");

class CSoundStackSave : public ServerClassOps::CServerBaseEntity {
public:
    const char* m_iszStackName; // +0x440
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CSoundStackSave() { m_iszStackName = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CSoundStackSave() override;
};
static_assert(sizeof(CSoundStackSave) == 0x448, "CSoundStackSave size");

class CBaseDMStart : public ServerClassOps::CServerBaseEntity {
public:
    const char* m_Master; // +0x440
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CBaseDMStart() { m_Master = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CBaseDMStart() override;
};
static_assert(sizeof(CBaseDMStart) == 0x448, "CBaseDMStart size");

class CAI_ChangeTarget : public ServerClassOps::CServerBaseEntity {
public:
    const char* m_iszNewTarget; // +0x440
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CAI_ChangeTarget() { m_iszNewTarget = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CAI_ChangeTarget() override;
};
static_assert(sizeof(CAI_ChangeTarget) == 0x448, "CAI_ChangeTarget size");

// --- 189 B (7) ---
namespace ServerClassOps {
class CServerDetailControllerBase : public CServerBaseEntity {
public:
    // noinline: force-inline singleton registration before derived vtable write
    __forceinline CServerDetailControllerBase() { g_pDetailController = reinterpret_cast<CEnvDetailController*>(this); }
};
} // namespace ServerClassOps

class CEnvDetailController : public ServerClassOps::CServerDetailControllerBase {
public:
    float m_flFadeStartDist; // +0x440
    float m_flFadeEndDist;   // +0x444
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CEnvDetailController()
        : m_flFadeStartDist(0.0f)
        , m_flFadeEndDist(0.0f)
    {}
    virtual void* GetSchemaBinding() override;
    virtual ~CEnvDetailController() override;
};
static_assert(sizeof(CEnvDetailController) == 0x448, "CEnvDetailController size");

class CPointPrefab : public ServerClassOps::CServerBaseEntity {
public:
    const char* m_targetMapName;     // +0x440
    const char* m_forceWorldGroupID; // +0x448
    bool m_fixupNames;               // +0x450
    uint8_t m_PadTail[7];            // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x458)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CPointPrefab() { m_targetMapName = nullptr; m_forceWorldGroupID = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CPointPrefab() override;
};
static_assert(sizeof(CPointPrefab) == 0x458, "CPointPrefab size");

class CFuncInteractionLayerClip : public ServerClassOps::CServerBaseModelEntity {
public:
    bool m_bDisabled;                // +0x638
    const char* m_iszInteractsAs;    // +0x640
    const char* m_iszInteractsWith;  // +0x648
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFuncInteractionLayerClip() { m_iszInteractsAs = nullptr; m_iszInteractsWith = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CFuncInteractionLayerClip() override;
};
static_assert(sizeof(CFuncInteractionLayerClip) == 0x650, "CFuncInteractionLayerClip size");

class CLogicCollisionPair : public ServerClassOps::CServerBaseEntity {
public:
    const char* m_nameAttach1; // +0x440
    const char* m_nameAttach2; // +0x448
    bool m_disabled;           // +0x450
    bool m_succeeded;          // +0x451
    uint8_t m_PadTail[6];      // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x458)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CLogicCollisionPair() { m_nameAttach1 = nullptr; m_nameAttach2 = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CLogicCollisionPair() override;
};
static_assert(sizeof(CLogicCollisionPair) == 0x458, "CLogicCollisionPair size");

class CPointHMDAnchor : public ServerClassOps::CServerBaseEntity {
public:
    bool m_bDisabled;       // +0x440
    float m_flEnableTime;   // +0x444
    int32_t m_nPlayerIndex; // +0x448
    uint32_t m_Pad44c;      // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x450)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CPointHMDAnchor() { m_bDisabled = false; m_flEnableTime = 0.0f; m_nPlayerIndex = 0; }
    virtual void* GetSchemaBinding() override;
    virtual ~CPointHMDAnchor() override;
};
static_assert(sizeof(CPointHMDAnchor) == 0x450, "CPointHMDAnchor size");

class CPointHMDAnchorOverride : public CPointHMDAnchor {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CPointHMDAnchorOverride() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CPointHMDAnchorOverride() override;
};
static_assert(sizeof(CPointHMDAnchorOverride) == 0x450, "CPointHMDAnchorOverride size");

class CAI_ChangeHintGroup : public ServerClassOps::CServerBaseEntity {
public:
    int32_t m_iSearchType;         // +0x440
    const char* m_strSearchName;   // +0x448
    const char* m_strNewHintGroup; // +0x450
    float m_flRadius;              // +0x458
    bool m_bHintGroupNavLimiting;  // +0x45c
    uint8_t m_PadTail[3];          // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x460)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CAI_ChangeHintGroup() { m_strSearchName = nullptr; m_strNewHintGroup = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CAI_ChangeHintGroup() override;
};
static_assert(sizeof(CAI_ChangeHintGroup) == 0x460, "CAI_ChangeHintGroup size");

// --- 192 B (2) ---
class CPointGamestatsCounter : public ServerClassOps::CServerBaseEntity {
public:
    const char* m_strStatisticName; // +0x440
    bool m_bDisabled;               // +0x448
    uint8_t m_PadTail[7];           // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x450)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CPointGamestatsCounter() { m_strStatisticName = nullptr; m_bDisabled = false; }
    virtual void* GetSchemaBinding() override;
    virtual ~CPointGamestatsCounter() override;
};
static_assert(sizeof(CPointGamestatsCounter) == 0x450, "CPointGamestatsCounter size");

class CLogicDistanceAutosave : public ServerClassOps::CServerBaseEntity {
public:
    const char* m_iszTargetEntity; // +0x440
    float m_flDistanceToPlayer;    // +0x448
    bool m_bForceNewLevelUnit;     // +0x44c
    bool m_bCheckCough;            // +0x44d
    bool m_bThinkDangerous;        // +0x44e
    float m_flDangerousTime;       // +0x450
    uint32_t m_Pad454;             // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x458)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CLogicDistanceAutosave() { m_iszTargetEntity = nullptr; m_bCheckCough = false; }
    virtual void* GetSchemaBinding() override;
    virtual ~CLogicDistanceAutosave() override;
};
static_assert(sizeof(CLogicDistanceAutosave) == 0x458, "CLogicDistanceAutosave size");

// --- 194 B (2) ---
class CDAC_Ability_Anessix_Passive : public ServerClassOps::CServerDACAbility {
public:
    uint32_t m_hCompanion; // +0x538
    int32_t m_nDeaths;     // +0x53c
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Anessix_Passive() { m_hCompanion = 0xFFFFFFFFu; m_nDeaths = 0; }
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Anessix_Passive() override;
};
static_assert(sizeof(CDAC_Ability_Anessix_Passive) == 0x540, "CDAC_Ability_Anessix_Passive size");

class CSkyboxReference : public ServerClassOps::CServerBaseEntity {
public:
    uint32_t m_worldGroupId; // +0x440
    uint32_t m_hSkyCamera;   // +0x444
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CSkyboxReference() { m_worldGroupId = 0; m_hSkyCamera = 0xFFFFFFFFu; }
    virtual void* GetSchemaBinding() override;
    virtual ~CSkyboxReference() override;
};
static_assert(sizeof(CSkyboxReference) == 0x448, "CSkyboxReference size");

// --- 195 B (4) ---
class CFuncVPhysicsClip : public ServerClassOps::CServerBaseModelEntity {
public:
    const char* m_iFilterName; // +0x638
    uint32_t m_hFilter;        // +0x640
    bool m_bDisabled;          // +0x644
    uint8_t m_PadTail[3];      // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x648)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFuncVPhysicsClip() { m_iFilterName = nullptr; m_hFilter = 0xFFFFFFFFu; }
    virtual void* GetSchemaBinding() override;
    virtual ~CFuncVPhysicsClip() override;
};
static_assert(sizeof(CFuncVPhysicsClip) == 0x648, "CFuncVPhysicsClip size");

class CPointPush : public ServerClassOps::CServerBaseEntity {
public:
    bool m_bEnabled;            // +0x440
    float m_flMagnitude;        // +0x444
    float m_flRadius;           // +0x448
    float m_flInnerRadius;      // +0x44c
    float m_flConeOfInfluence;  // +0x450
    const char* m_iszFilterName;// +0x458
    uint32_t m_hFilter;         // +0x460
    uint32_t m_Pad464;          // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x468)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CPointPush() { m_iszFilterName = nullptr; m_hFilter = 0xFFFFFFFFu; }
    virtual void* GetSchemaBinding() override;
    virtual ~CPointPush() override;
};
static_assert(sizeof(CPointPush) == 0x468, "CPointPush size");

class CTriggerVolume : public ServerClassOps::CServerBaseModelEntity {
public:
    const char* m_iFilterName; // +0x638
    uint32_t m_hFilter;        // +0x640
    uint32_t m_Pad644;         // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x648)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CTriggerVolume() { m_iFilterName = nullptr; m_hFilter = 0xFFFFFFFFu; }
    virtual void* GetSchemaBinding() override;
    virtual ~CTriggerVolume() override;
};
static_assert(sizeof(CTriggerVolume) == 0x648, "CTriggerVolume size");

// --- 202 B (9) ---
class CTriggerMultiple : public ServerClassOps::CServerBaseTrigger {
public:
    CEntityIOOutput m_OnTrigger; // +0x7e0
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CTriggerMultiple() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CTriggerMultiple() override;
};
static_assert(sizeof(CTriggerMultiple) == 0x808, "CTriggerMultiple size");

class CScriptTriggerMultiple : public CTriggerMultiple {
public:
    float m_vExtent[3]; // +0x808
    uint32_t m_Pad814;  // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x818)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CScriptTriggerMultiple() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CScriptTriggerMultiple() override;
};
static_assert(sizeof(CScriptTriggerMultiple) == 0x818, "CScriptTriggerMultiple size");

class CTriggerOnce : public CTriggerMultiple {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CTriggerOnce() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CTriggerOnce() override;
};
static_assert(sizeof(CTriggerOnce) == 0x808, "CTriggerOnce size");

class CScriptTriggerOnce : public CTriggerOnce {
public:
    float m_vExtent[3]; // +0x808
    uint32_t m_Pad814;  // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x818)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CScriptTriggerOnce() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CScriptTriggerOnce() override;
};
static_assert(sizeof(CScriptTriggerOnce) == 0x818, "CScriptTriggerOnce size");

class CTriggerRemove : public ServerClassOps::CServerBaseTrigger {
public:
    CEntityIOOutput m_OnRemove; // +0x7e0
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CTriggerRemove() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CTriggerRemove() override;
};
static_assert(sizeof(CTriggerRemove) == 0x808, "CTriggerRemove size");

class CTriggerDetectBulletFire : public ServerClassOps::CServerBaseTrigger {
public:
    bool m_bPlayerFireOnly;                 // +0x7e0
    CEntityIOOutput m_OnDetectedBulletFire; // +0x7e8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CTriggerDetectBulletFire() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CTriggerDetectBulletFire() override;
};
static_assert(sizeof(CTriggerDetectBulletFire) == 0x810, "CTriggerDetectBulletFire size");

class CCredits : public ServerClassOps::CServerBaseEntity {
public:
    CEntityIOOutput m_OnCreditsDone; // +0x440
    bool m_bRolledOutroCredits;      // +0x468
    float m_flLogoLength;            // +0x46c
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CCredits() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CCredits() override;
};
static_assert(sizeof(CCredits) == 0x470, "CCredits size");

class CFuncNavBlocker : public ServerClassOps::CServerBaseModelEntity {
public:
    bool m_bDisabled;            // +0x638
    int32_t m_nBlockedTeamNumber;// +0x63c
    void* m_pNavBlockerData;     // +0x640
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFuncNavBlocker() { m_bDisabled = false; m_nBlockedTeamNumber = -1; m_pNavBlockerData = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CFuncNavBlocker() override;
};
static_assert(sizeof(CFuncNavBlocker) == 0x648, "CFuncNavBlocker size");

class CScriptNavBlocker : public CFuncNavBlocker {
public:
    float m_vExtent[3]; // +0x648
    uint32_t m_Pad654;  // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x658)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CScriptNavBlocker() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CScriptNavBlocker() override;
};
static_assert(sizeof(CScriptNavBlocker) == 0x658, "CScriptNavBlocker size");

// --- 209 B (4) ---
class CPhysExplosion : public ServerClassOps::CServerBaseEntity {
public:
    bool m_bExplodeOnSpawn;              // +0x440
    float m_damage;                      // +0x444
    float m_radius;                      // +0x448
    const char* m_targetEntityName;      // +0x450
    float m_flInnerRadius;               // +0x458
    float m_flPushScale;                 // +0x45c
    bool m_bConvertToDebrisWhenPossible; // +0x460
    CEntityIOOutput m_OnPushedPlayer;    // +0x468
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CPhysExplosion() : m_targetEntityName(nullptr) {}
    virtual void* GetSchemaBinding() override;
    virtual ~CPhysExplosion() override;
};
static_assert(sizeof(CPhysExplosion) == 0x490, "CPhysExplosion size");

class CLogicAchievement : public ServerClassOps::CServerBaseEntity {
public:
    bool m_bDisabled;                    // +0x440
    const char* m_iszAchievementEventID; // +0x448
    CEntityIOOutput m_OnFired;           // +0x450
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CLogicAchievement() { m_iszAchievementEventID = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CLogicAchievement() override;
};
static_assert(sizeof(CLogicAchievement) == 0x478, "CLogicAchievement size");

class CTriggerActiveWeaponDetect : public ServerClassOps::CServerBaseTrigger {
public:
    CEntityIOOutput m_OnTouchedActiveWeapon; // +0x7e0
    const char* m_iszWeaponClassName;        // +0x808
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CTriggerActiveWeaponDetect() { m_iszWeaponClassName = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CTriggerActiveWeaponDetect() override;
};
static_assert(sizeof(CTriggerActiveWeaponDetect) == 0x810, "CTriggerActiveWeaponDetect size");

// --- 222 B (7) ---
class CFilterLOS : public ServerClassOps::CServerBaseFilter {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CFilterLOS() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CFilterLOS() override;
};
static_assert(sizeof(CFilterLOS) == 0x498, "CFilterLOS size");

class CLogicRelay : public ServerClassOps::CServerBaseEntity {
public:
    CEntityIOOutput m_OnTrigger; // +0x440
    CEntityIOOutput m_OnSpawn;   // +0x468
    bool m_bDisabled;            // +0x490
    bool m_bWaitForRefire;       // +0x491
    bool m_bTriggerOnce;         // +0x492
    bool m_bFastRetrigger;       // +0x493
    bool m_bPassthoughCaller;    // +0x494
    uint8_t m_PadTail[3];        // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x498)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CLogicRelay() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CLogicRelay() override;
};
static_assert(sizeof(CLogicRelay) == 0x498, "CLogicRelay size");

class FilterTeam : public ServerClassOps::CServerBaseFilter {
public:
    int32_t m_iFilterTeam; // +0x498
    uint32_t m_Pad49c;     // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x4a0)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline FilterTeam() {}
    virtual void* GetSchemaBinding() override;
    virtual ~FilterTeam() override;
};
static_assert(sizeof(FilterTeam) == 0x4a0, "FilterTeam size");

class CFilterMassGreater : public ServerClassOps::CServerBaseFilter {
public:
    float m_fFilterMass; // +0x498
    uint32_t m_Pad49c;   // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x4a0)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CFilterMassGreater() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CFilterMassGreater() override;
};
static_assert(sizeof(CFilterMassGreater) == 0x4a0, "CFilterMassGreater size");

class FilterDamageType : public ServerClassOps::CServerBaseFilter {
public:
    int32_t m_iDamageType; // +0x498
    uint32_t m_Pad49c;     // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x4a0)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline FilterDamageType() {}
    virtual void* GetSchemaBinding() override;
    virtual ~FilterDamageType() override;
};
static_assert(sizeof(FilterDamageType) == 0x4a0, "FilterDamageType size");

class FilterHealth : public ServerClassOps::CServerBaseFilter {
public:
    bool m_bAdrenalineActive; // +0x498
    int32_t m_iHealthMin;     // +0x49c
    int32_t m_iHealthMax;     // +0x4a0
    uint32_t m_Pad4a4;        // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x4a8)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline FilterHealth() {}
    virtual void* GetSchemaBinding() override;
    virtual ~FilterHealth() override;
};
static_assert(sizeof(FilterHealth) == 0x4a8, "FilterHealth size");

class CPointPlayerMoveConstraint : public ServerClassOps::CServerBaseEntity {
public:
    float m_flRadius;                       // +0x440
    float m_flConstraintWidth;              // +0x444
    float m_flSpeedFactor;                  // +0x448
    float m_flRadiusSquared;                // +0x44c
    ServerUtlVectorRaw m_hConstrainedPlayers;// +0x450
    CEntityIOOutput m_OnConstraintBroken;   // +0x468
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CPointPlayerMoveConstraint() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CPointPlayerMoveConstraint() override;
};
static_assert(sizeof(CPointPlayerMoveConstraint) == 0x490, "CPointPlayerMoveConstraint size");

// --- 229 B (6) ---
class CFilterClass : public ServerClassOps::CServerBaseFilter {
public:
    const char* m_iFilterClass; // +0x498
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFilterClass() { m_iFilterClass = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CFilterClass() override;
};
static_assert(sizeof(CFilterClass) == 0x4a0, "CFilterClass size");

class CChangeLevel : public ServerClassOps::CServerBaseTrigger {
public:
    const char* m_sMapName;          // +0x7e0
    const char* m_sLandmarkName;     // +0x7e8
    CEntityIOOutput m_OnChangeLevel; // +0x7f0
    bool m_bTouched;                 // +0x818
    bool m_bNoTouch;                 // +0x819
    bool m_bNewChapter;              // +0x81a
    uint8_t m_PadTail[5];            // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x820)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CChangeLevel()
        : m_sMapName(nullptr)
        , m_sLandmarkName(nullptr)
    {
        m_bTouched = false;
        m_bNoTouch = false;
        m_bNewChapter = false;
    }
    virtual void* GetSchemaBinding() override;
    virtual ~CChangeLevel() override;
};
static_assert(sizeof(CChangeLevel) == 0x820, "CChangeLevel size");

class CFilterName : public ServerClassOps::CServerBaseFilter {
public:
    const char* m_iFilterName; // +0x498
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFilterName() { m_iFilterName = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CFilterName() override;
};
static_assert(sizeof(CFilterName) == 0x4a0, "CFilterName size");

class CFilterModel : public ServerClassOps::CServerBaseFilter {
public:
    const char* m_iFilterModel; // +0x498
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFilterModel() { m_iFilterModel = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CFilterModel() override;
};
static_assert(sizeof(CFilterModel) == 0x4a0, "CFilterModel size");

class CFilterContext : public ServerClassOps::CServerBaseFilter {
public:
    const char* m_iFilterContext; // +0x498
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFilterContext() { m_iFilterContext = nullptr; }
    virtual void* GetSchemaBinding() override;
    virtual ~CFilterContext() override;
};
static_assert(sizeof(CFilterContext) == 0x4a0, "CFilterContext size");

// --- 241 B (7) ---
class CMarkupVolumeWithRef : public ServerClassOps::CServerMarkupVolumeTagged {
public:
    bool m_bUseRef;      // +0x678
    float m_vRefPos[3];  // +0x67c
    float m_flRefDot;    // +0x688
    uint32_t m_Pad68c;   // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x690)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CMarkupVolumeWithRef() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CMarkupVolumeWithRef() override;
};
static_assert(sizeof(CMarkupVolumeWithRef) == 0x690, "CMarkupVolumeWithRef size");

class CMarkupVolumeTagged_Group : public ServerClassOps::CServerMarkupVolumeTagged {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CMarkupVolumeTagged_Group() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CMarkupVolumeTagged_Group() override;
};
static_assert(sizeof(CMarkupVolumeTagged_Group) == 0x678, "CMarkupVolumeTagged_Group size");

class CMarkupVolumeTagged_Nav : public ServerClassOps::CServerMarkupVolumeTagged {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CMarkupVolumeTagged_Nav() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CMarkupVolumeTagged_Nav() override;
};
static_assert(sizeof(CMarkupVolumeTagged_Nav) == 0x678, "CMarkupVolumeTagged_Nav size");

class CMarkupVolumeTagged_NavL4D : public ServerClassOps::CServerMarkupVolumeTagged {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CMarkupVolumeTagged_NavL4D() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CMarkupVolumeTagged_NavL4D() override;
};
static_assert(sizeof(CMarkupVolumeTagged_NavL4D) == 0x678, "CMarkupVolumeTagged_NavL4D size");

class CMarkupVolumeTagged_NavHLVR : public ServerClassOps::CServerMarkupVolumeTagged {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CMarkupVolumeTagged_NavHLVR() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CMarkupVolumeTagged_NavHLVR() override;
};
static_assert(sizeof(CMarkupVolumeTagged_NavHLVR) == 0x678, "CMarkupVolumeTagged_NavHLVR size");

class CMarkupVolumeTagged_AI_HLVR : public CMarkupVolumeWithRef {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CMarkupVolumeTagged_AI_HLVR() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CMarkupVolumeTagged_AI_HLVR() override;
};
static_assert(sizeof(CMarkupVolumeTagged_AI_HLVR) == 0x690, "CMarkupVolumeTagged_AI_HLVR size");

class CMarkupVolumeTagged_NavCitadel : public CMarkupVolumeWithRef {
public:
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CMarkupVolumeTagged_NavCitadel() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CMarkupVolumeTagged_NavCitadel() override;
};
static_assert(sizeof(CMarkupVolumeTagged_NavCitadel) == 0x690, "CMarkupVolumeTagged_NavCitadel size");

// --- 246 B (4) ---
class CPhysBallSocket : public ServerClassOps::CServerPhysConstraint {
public:
    float m_flFriction; // +0x498
    uint32_t m_Pad49c;  // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x4a0)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CPhysBallSocket() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CPhysBallSocket() override;
};
static_assert(sizeof(CPhysBallSocket) == 0x4a0, "CPhysBallSocket size");

class CPhysPulley : public ServerClassOps::CServerPhysConstraint {
public:
    float m_position2[3]; // +0x498
    float m_offset[6];    // +0x4a4
    float m_addLength;    // +0x4bc
    float m_gearRatio;    // +0x4c0
    uint32_t m_Pad4c4;    // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x4c8)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CPhysPulley() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CPhysPulley() override;
};
static_assert(sizeof(CPhysPulley) == 0x4c8, "CPhysPulley size");

class CPhysLength : public ServerClassOps::CServerPhysConstraint {
public:
    float m_offset[6];    // +0x498
    float m_vecAttach[3]; // +0x4b0
    float m_addLength;    // +0x4bc
    float m_minLength;    // +0x4c0
    float m_totalLength;  // +0x4c4
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CPhysLength() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CPhysLength() override;
};
static_assert(sizeof(CPhysLength) == 0x4c8, "CPhysLength size");

class CRagdollConstraint : public ServerClassOps::CServerPhysConstraint {
public:
    float m_xmin;      // +0x498
    float m_xmax;      // +0x49c
    float m_ymin;      // +0x4a0
    float m_ymax;      // +0x4a4
    float m_zmin;      // +0x4a8
    float m_zmax;      // +0x4ac
    float m_xfriction; // +0x4b0
    float m_yfriction; // +0x4b4
    float m_zfriction; // +0x4b8
    uint32_t m_Pad4bc; // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x4c0)
    // noinline: force-inline empty derived ctor into ClassOpsDispatch
    __forceinline CRagdollConstraint() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CRagdollConstraint() override;
};
static_assert(sizeof(CRagdollConstraint) == 0x4c0, "CRagdollConstraint size");


// --- 261 B (11) ---
class CDAC_Ability_Luna_MoonGlaive : public ServerClassOps::CServerDACAbility {
public:
    int32_t m_iAttackIndex;          // +0x538 (schema: CDAC_Ability_Luna_MoonGlaive::m_iAttackIndex)
    uint32_t m_Pad53c;               // RULE-EXCEPTION: filler-member, alignment gap before vector array
    ServerUtlVectorRaw m_AbilityVecs[4]; // +0x540..+0x5a0
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Luna_MoonGlaive() { m_iAttackIndex = 0; }
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Luna_MoonGlaive() override;
};
static_assert(sizeof(CDAC_Ability_Luna_MoonGlaive) == 0x5a0, "CDAC_Ability_Luna_MoonGlaive size");

class CDAC_Item_ManaSponge : public ServerClassOps::CServerDACItem {
public:
    ServerUtlVectorRaw m_ExtraVec0; // +0x578
    ServerUtlVectorRaw m_ExtraVec1; // +0x590
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Item_ManaSponge() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Item_ManaSponge() override;
};
static_assert(sizeof(CDAC_Item_ManaSponge) == 0x5a8, "CDAC_Item_ManaSponge size");

class CDAC_Item_TranquilBoots : public ServerClassOps::CServerDACItem {
public:
    ServerUtlVectorRaw m_ExtraVec0; // +0x578
    ServerUtlVectorRaw m_ExtraVec1; // +0x590
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Item_TranquilBoots() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Item_TranquilBoots() override;
};
static_assert(sizeof(CDAC_Item_TranquilBoots) == 0x5a8, "CDAC_Item_TranquilBoots size");

class CDAC_Item_MaskOfMadnessOld : public ServerClassOps::CServerDACItem {
public:
    ServerUtlVectorRaw m_ExtraVec0; // +0x578
    ServerUtlVectorRaw m_ExtraVec1; // +0x590
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Item_MaskOfMadnessOld() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Item_MaskOfMadnessOld() override;
};
static_assert(sizeof(CDAC_Item_MaskOfMadnessOld) == 0x5a8, "CDAC_Item_MaskOfMadnessOld size");

class CDAC_Item_DagonOLD : public ServerClassOps::CServerDACItem {
public:
    ServerUtlVectorRaw m_ExtraVec0; // +0x578
    ServerUtlVectorRaw m_ExtraVec1; // +0x590
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Item_DagonOLD() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Item_DagonOLD() override;
};
static_assert(sizeof(CDAC_Item_DagonOLD) == 0x5a8, "CDAC_Item_DagonOLD size");

class CDAC_Item_HeartOfTarrasqueOld : public ServerClassOps::CServerDACItem {
public:
    ServerUtlVectorRaw m_ExtraVec0; // +0x578
    ServerUtlVectorRaw m_ExtraVec1; // +0x590
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Item_HeartOfTarrasqueOld() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Item_HeartOfTarrasqueOld() override;
};
static_assert(sizeof(CDAC_Item_HeartOfTarrasqueOld) == 0x5a8, "CDAC_Item_HeartOfTarrasqueOld size");

class CDAC_Item_Never_Die_Hat : public ServerClassOps::CServerDACItem {
public:
    ServerUtlVectorRaw m_ExtraVec0; // +0x578
    ServerUtlVectorRaw m_ExtraVec1; // +0x590
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Item_Never_Die_Hat() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Item_Never_Die_Hat() override;
};
static_assert(sizeof(CDAC_Item_Never_Die_Hat) == 0x5a8, "CDAC_Item_Never_Die_Hat size");

class CDAC_Item_BlightStone : public ServerClassOps::CServerDACItem {
public:
    ServerUtlVectorRaw m_ExtraVec0; // +0x578
    ServerUtlVectorRaw m_ExtraVec1; // +0x590
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Item_BlightStone() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Item_BlightStone() override;
};
static_assert(sizeof(CDAC_Item_BlightStone) == 0x5a8, "CDAC_Item_BlightStone size");

class CDAC_Item_Hood_Of_DefianceOld : public ServerClassOps::CServerDACItem {
public:
    ServerUtlVectorRaw m_ExtraVec0; // +0x578
    ServerUtlVectorRaw m_ExtraVec1; // +0x590
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Item_Hood_Of_DefianceOld() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Item_Hood_Of_DefianceOld() override;
};
static_assert(sizeof(CDAC_Item_Hood_Of_DefianceOld) == 0x5a8, "CDAC_Item_Hood_Of_DefianceOld size");

class CDAC_Item_SheepStickOLD : public ServerClassOps::CServerDACItem {
public:
    ServerUtlVectorRaw m_ExtraVec0; // +0x578
    ServerUtlVectorRaw m_ExtraVec1; // +0x590
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Item_SheepStickOLD() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Item_SheepStickOLD() override;
};
static_assert(sizeof(CDAC_Item_SheepStickOLD) == 0x5a8, "CDAC_Item_SheepStickOLD size");

class CDAC_Item_DragonLance : public ServerClassOps::CServerDACItem {
public:
    ServerUtlVectorRaw m_ExtraVec0; // +0x578
    ServerUtlVectorRaw m_ExtraVec1; // +0x590
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Item_DragonLance() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Item_DragonLance() override;
};
static_assert(sizeof(CDAC_Item_DragonLance) == 0x5a8, "CDAC_Item_DragonLance size");


// --- 299 B (12) ---

class CDAC_Ability_Slark_DarkPact : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Slark_DarkPact() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Slark_DarkPact() override;
};
static_assert(sizeof(CDAC_Ability_Slark_DarkPact) == 0x5c8, "CDAC_Ability_Slark_DarkPact size");

class CDAC_Ogre_Magi_Bloodlust : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ogre_Magi_Bloodlust() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ogre_Magi_Bloodlust() override;
};
static_assert(sizeof(CDAC_Ogre_Magi_Bloodlust) == 0x5c8, "CDAC_Ogre_Magi_Bloodlust size");

class CDAC_Lycan_WolfSpawnAndShift : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Lycan_WolfSpawnAndShift() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Lycan_WolfSpawnAndShift() override;
};
static_assert(sizeof(CDAC_Lycan_WolfSpawnAndShift) == 0x5c8, "CDAC_Lycan_WolfSpawnAndShift size");

class CDAC_Ability_Beastmaster_WildAxes : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Beastmaster_WildAxes() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Beastmaster_WildAxes() override;
};
static_assert(sizeof(CDAC_Ability_Beastmaster_WildAxes) == 0x5c8, "CDAC_Ability_Beastmaster_WildAxes size");

class CDAC_Ability_Broodmother_Spawn_Spiderlings : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Broodmother_Spawn_Spiderlings() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Broodmother_Spawn_Spiderlings() override;
};
static_assert(sizeof(CDAC_Ability_Broodmother_Spawn_Spiderlings) == 0x5c8, "CDAC_Ability_Broodmother_Spawn_Spiderlings size");

class CDAC_Ability_Shadow_Demon_Demonic_Purge : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Shadow_Demon_Demonic_Purge() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Shadow_Demon_Demonic_Purge() override;
};
static_assert(sizeof(CDAC_Ability_Shadow_Demon_Demonic_Purge) == 0x5c8, "CDAC_Ability_Shadow_Demon_Demonic_Purge size");

class CDAC_Ability_Luna_Eclipse : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Luna_Eclipse() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Luna_Eclipse() override;
};
static_assert(sizeof(CDAC_Ability_Luna_Eclipse) == 0x5c8, "CDAC_Ability_Luna_Eclipse size");

class CDAC_Ability_VengefulSpirit_WaveOfTerror : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_VengefulSpirit_WaveOfTerror() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_VengefulSpirit_WaveOfTerror() override;
};
static_assert(sizeof(CDAC_Ability_VengefulSpirit_WaveOfTerror) == 0x5c8, "CDAC_Ability_VengefulSpirit_WaveOfTerror size");

class CDAC_Ability_Pangolier_ShieldCrash : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Pangolier_ShieldCrash() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Pangolier_ShieldCrash() override;
};
static_assert(sizeof(CDAC_Ability_Pangolier_ShieldCrash) == 0x5c8, "CDAC_Ability_Pangolier_ShieldCrash size");

class CDAC_Ability_Anessix_MartyrsBoon : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Anessix_MartyrsBoon() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Anessix_MartyrsBoon() override;
};
static_assert(sizeof(CDAC_Ability_Anessix_MartyrsBoon) == 0x5c8, "CDAC_Ability_Anessix_MartyrsBoon size");

class CDAC_Ability_Storm_Spirit_Ball_Lightning : public ServerClassOps::CServerDACAbility {
public:
    int32_t m_nProjectileID;         // +0x538
    float m_vProjectileLocation[3];  // +0x53c
    uint32_t m_hHitHero;             // +0x548
    uint32_t m_Pad54c;               // RULE-EXCEPTION: filler-member, alignment gap before vector array
    uint64_t m_Unk550;               // +0x550 // RULE-EXCEPTION: filler-member, non-schema gap before vector array
    ServerUtlVectorRaw m_AbilityVecs[5]; // +0x558..+0x5d0
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Storm_Spirit_Ball_Lightning()
        : m_nProjectileID(-1)
        , m_hHitHero(0xFFFFFFFFu)
    {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Storm_Spirit_Ball_Lightning() override;
};
static_assert(sizeof(CDAC_Ability_Storm_Spirit_Ball_Lightning) == 0x5d0, "CDAC_Ability_Storm_Spirit_Ball_Lightning size");

class CDAC_Ability_Spectre_3star : public ServerClassOps::CServerDACAbility {
public:
    ServerUtlVectorRaw m_AbilityVecs[6]; // +0x538..+0x5c8
    float m_vStartPos[3];                // +0x5c8
    uint32_t m_Pad5d4;                   // RULE-EXCEPTION: filler-member, tail alignment padding (sizeof 0x5d8)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Spectre_3star() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Spectre_3star() override;
};
static_assert(sizeof(CDAC_Ability_Spectre_3star) == 0x5d8, "CDAC_Ability_Spectre_3star size");

template <typename T>
void* ClassOpsDispatch(int op, T* pObj) {
    switch (op) {
    case CLASSOP_NEW:
        return new T;
    case CLASSOP_DELETE:
        delete pObj;
        return reinterpret_cast<void*>(1);
    case CLASSOP_PLACEMENT_NEW:
        return ::new (pObj) T;
    case CLASSOP_DESTRUCT:
        pObj->~T();
        return reinterpret_cast<void*>(1);
    case CLASSOP_RUN:
        return pObj->GetSchemaBinding();
    }
    return nullptr;
}

template void* ClassOpsDispatch<CFuncOccluder>(int, CFuncOccluder*);
template void* ClassOpsDispatch<CMarkupVolume>(int, CMarkupVolume*);
template void* ClassOpsDispatch<CSpotlightEnd>(int, CSpotlightEnd*);
template void* ClassOpsDispatch<CFunc_LOD>(int, CFunc_LOD*);
template void* ClassOpsDispatch<CDAC_Ability_Enno_AirBrawl>(int, CDAC_Ability_Enno_AirBrawl*);
template void* ClassOpsDispatch<CFuncConveyor>(int, CFuncConveyor*);
template void* ClassOpsDispatch<CInfoOverlayAccessor>(int, CInfoOverlayAccessor*);
template void* ClassOpsDispatch<CLight>(int, CLight*);
template void* ClassOpsDispatch<CPhysImpact>(int, CPhysImpact*);
template void* ClassOpsDispatch<CTriggerTeleport>(int, CTriggerTeleport*);
template void* ClassOpsDispatch<CInfoGameEventProxy>(int, CInfoGameEventProxy*);
template void* ClassOpsDispatch<CDecal>(int, CDecal*);
template void* ClassOpsDispatch<CLightSpot>(int, CLightSpot*);
template void* ClassOpsDispatch<CLightSpotAlias_light_glspot>(int, CLightSpotAlias_light_glspot*);
template void* ClassOpsDispatch<CLightDirectional>(int, CLightDirectional*);
template void* ClassOpsDispatch<CLogicGameEvent>(int, CLogicGameEvent*);
template void* ClassOpsDispatch<CPhysicsEntitySolver>(int, CPhysicsEntitySolver*);
template void* ClassOpsDispatch<CSoundStackSave>(int, CSoundStackSave*);
template void* ClassOpsDispatch<CBaseDMStart>(int, CBaseDMStart*);
template void* ClassOpsDispatch<CAI_ChangeTarget>(int, CAI_ChangeTarget*);
template void* ClassOpsDispatch<CEnvDetailController>(int, CEnvDetailController*);
template void* ClassOpsDispatch<CPointPrefab>(int, CPointPrefab*);
template void* ClassOpsDispatch<CFuncInteractionLayerClip>(int, CFuncInteractionLayerClip*);
template void* ClassOpsDispatch<CLogicCollisionPair>(int, CLogicCollisionPair*);
template void* ClassOpsDispatch<CPointHMDAnchor>(int, CPointHMDAnchor*);
template void* ClassOpsDispatch<CPointHMDAnchorOverride>(int, CPointHMDAnchorOverride*);
template void* ClassOpsDispatch<CAI_ChangeHintGroup>(int, CAI_ChangeHintGroup*);
template void* ClassOpsDispatch<CPointGamestatsCounter>(int, CPointGamestatsCounter*);
template void* ClassOpsDispatch<CLogicDistanceAutosave>(int, CLogicDistanceAutosave*);
template void* ClassOpsDispatch<CDAC_Ability_Anessix_Passive>(int, CDAC_Ability_Anessix_Passive*);
template void* ClassOpsDispatch<CSkyboxReference>(int, CSkyboxReference*);
template void* ClassOpsDispatch<CFuncVPhysicsClip>(int, CFuncVPhysicsClip*);
template void* ClassOpsDispatch<CPointPush>(int, CPointPush*);
template void* ClassOpsDispatch<CTriggerVolume>(int, CTriggerVolume*);
template void* ClassOpsDispatch<CTriggerMultiple>(int, CTriggerMultiple*);
template void* ClassOpsDispatch<CFuncNavBlocker>(int, CFuncNavBlocker*);
template void* ClassOpsDispatch<CCredits>(int, CCredits*);
template void* ClassOpsDispatch<CTriggerRemove>(int, CTriggerRemove*);
template void* ClassOpsDispatch<CScriptTriggerMultiple>(int, CScriptTriggerMultiple*);
template void* ClassOpsDispatch<CTriggerOnce>(int, CTriggerOnce*);
template void* ClassOpsDispatch<CScriptTriggerOnce>(int, CScriptTriggerOnce*);
template void* ClassOpsDispatch<CTriggerDetectBulletFire>(int, CTriggerDetectBulletFire*);
template void* ClassOpsDispatch<CScriptNavBlocker>(int, CScriptNavBlocker*);
template void* ClassOpsDispatch<CPhysExplosion>(int, CPhysExplosion*);
template void* ClassOpsDispatch<CLogicAchievement>(int, CLogicAchievement*);
template void* ClassOpsDispatch<CTriggerActiveWeaponDetect>(int, CTriggerActiveWeaponDetect*);
template void* ClassOpsDispatch<CFilterLOS>(int, CFilterLOS*);
template void* ClassOpsDispatch<CLogicRelay>(int, CLogicRelay*);
template void* ClassOpsDispatch<FilterTeam>(int, FilterTeam*);
template void* ClassOpsDispatch<CFilterMassGreater>(int, CFilterMassGreater*);
template void* ClassOpsDispatch<FilterDamageType>(int, FilterDamageType*);
template void* ClassOpsDispatch<FilterHealth>(int, FilterHealth*);
template void* ClassOpsDispatch<CPointPlayerMoveConstraint>(int, CPointPlayerMoveConstraint*);
template void* ClassOpsDispatch<CFilterClass>(int, CFilterClass*);
template void* ClassOpsDispatch<CChangeLevel>(int, CChangeLevel*);
template void* ClassOpsDispatch<CFilterName>(int, CFilterName*);
template void* ClassOpsDispatch<CFilterModel>(int, CFilterModel*);
template void* ClassOpsDispatch<CFilterContext>(int, CFilterContext*);
template void* ClassOpsDispatch<CMarkupVolumeWithRef>(int, CMarkupVolumeWithRef*);
template void* ClassOpsDispatch<CMarkupVolumeTagged_Group>(int, CMarkupVolumeTagged_Group*);
template void* ClassOpsDispatch<CMarkupVolumeTagged_Nav>(int, CMarkupVolumeTagged_Nav*);
template void* ClassOpsDispatch<CMarkupVolumeTagged_NavL4D>(int, CMarkupVolumeTagged_NavL4D*);
template void* ClassOpsDispatch<CMarkupVolumeTagged_NavHLVR>(int, CMarkupVolumeTagged_NavHLVR*);
template void* ClassOpsDispatch<CMarkupVolumeTagged_AI_HLVR>(int, CMarkupVolumeTagged_AI_HLVR*);
template void* ClassOpsDispatch<CMarkupVolumeTagged_NavCitadel>(int, CMarkupVolumeTagged_NavCitadel*);
template void* ClassOpsDispatch<CPhysBallSocket>(int, CPhysBallSocket*);
template void* ClassOpsDispatch<CPhysPulley>(int, CPhysPulley*);
template void* ClassOpsDispatch<CPhysLength>(int, CPhysLength*);
template void* ClassOpsDispatch<CRagdollConstraint>(int, CRagdollConstraint*);

template void* ClassOpsDispatch<CDAC_Ability_Luna_MoonGlaive>(int, CDAC_Ability_Luna_MoonGlaive*);
template void* ClassOpsDispatch<CDAC_Item_ManaSponge>(int, CDAC_Item_ManaSponge*);
template void* ClassOpsDispatch<CDAC_Item_TranquilBoots>(int, CDAC_Item_TranquilBoots*);
template void* ClassOpsDispatch<CDAC_Item_MaskOfMadnessOld>(int, CDAC_Item_MaskOfMadnessOld*);
template void* ClassOpsDispatch<CDAC_Item_DagonOLD>(int, CDAC_Item_DagonOLD*);
template void* ClassOpsDispatch<CDAC_Item_HeartOfTarrasqueOld>(int, CDAC_Item_HeartOfTarrasqueOld*);
template void* ClassOpsDispatch<CDAC_Item_Never_Die_Hat>(int, CDAC_Item_Never_Die_Hat*);
template void* ClassOpsDispatch<CDAC_Item_BlightStone>(int, CDAC_Item_BlightStone*);
template void* ClassOpsDispatch<CDAC_Item_Hood_Of_DefianceOld>(int, CDAC_Item_Hood_Of_DefianceOld*);
template void* ClassOpsDispatch<CDAC_Item_SheepStickOLD>(int, CDAC_Item_SheepStickOLD*);
template void* ClassOpsDispatch<CDAC_Item_DragonLance>(int, CDAC_Item_DragonLance*);
template void* ClassOpsDispatch<CDAC_Ability_Slark_DarkPact>(int, CDAC_Ability_Slark_DarkPact*);
template void* ClassOpsDispatch<CDAC_Ogre_Magi_Bloodlust>(int, CDAC_Ogre_Magi_Bloodlust*);
template void* ClassOpsDispatch<CDAC_Lycan_WolfSpawnAndShift>(int, CDAC_Lycan_WolfSpawnAndShift*);
template void* ClassOpsDispatch<CDAC_Ability_Beastmaster_WildAxes>(int, CDAC_Ability_Beastmaster_WildAxes*);
template void* ClassOpsDispatch<CDAC_Ability_Broodmother_Spawn_Spiderlings>(int, CDAC_Ability_Broodmother_Spawn_Spiderlings*);
template void* ClassOpsDispatch<CDAC_Ability_Shadow_Demon_Demonic_Purge>(int, CDAC_Ability_Shadow_Demon_Demonic_Purge*);
template void* ClassOpsDispatch<CDAC_Ability_Storm_Spirit_Ball_Lightning>(int, CDAC_Ability_Storm_Spirit_Ball_Lightning*);
template void* ClassOpsDispatch<CDAC_Ability_Luna_Eclipse>(int, CDAC_Ability_Luna_Eclipse*);
template void* ClassOpsDispatch<CDAC_Ability_VengefulSpirit_WaveOfTerror>(int, CDAC_Ability_VengefulSpirit_WaveOfTerror*);
template void* ClassOpsDispatch<CDAC_Ability_Pangolier_ShieldCrash>(int, CDAC_Ability_Pangolier_ShieldCrash*);
template void* ClassOpsDispatch<CDAC_Ability_Spectre_3star>(int, CDAC_Ability_Spectre_3star*);
template void* ClassOpsDispatch<CDAC_Ability_Anessix_MartyrsBoon>(int, CDAC_Ability_Anessix_MartyrsBoon*);
