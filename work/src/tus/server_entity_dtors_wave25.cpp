// src: server.dll Entity Destructors Wave 25 (7 canonical 14.29.30148 funcs = 5,545 B):
//      0x93b060 CSceneEntity::~CSceneEntity (1,671 B)
//      0x316ab0 CDAC_Ability_Compound::~CDAC_Ability_Compound (1,582 B)
//      0x764f00 CEntityModelVectors::~CEntityModelVectors (934 B)
//      0x3b1d40 CEnvCombinedLightProbeVolume::~CEnvCombinedLightProbeVolume (603 B, /GL)
//      0x9313d0 CModelStrongHandleEntity::~CModelStrongHandleEntity (275 B)
//      0x3e12e0 CModelSpriteEntity::~CModelSpriteEntity (261 B)
//      0x95ad80 CSoundEventEntityBase::~CSoundEventEntityBase (219 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlvector.h"

typedef CStrongHandle<InfoForResourceTypeIMaterial2> CServerStrongHandle;

// ============================================================================
// Shared base classes
// ============================================================================
class IGlowResourceSystem {
public:
    virtual void GlowSlot0() {}  virtual void GlowSlot1() {}
    virtual void GlowSlot2() {}  virtual void GlowSlot3() {}
    virtual void GlowSlot4() {}  virtual void GlowSlot5() {}
    virtual void GlowSlot6() {}  virtual void GlowSlot7() {}
    virtual void GlowSlot8() {}  virtual void GlowSlot9() {}
    virtual void GlowSlot10() {} virtual void GlowSlot11() {}
    virtual void GlowSlot12() {} virtual void GlowSlot13() {}
    virtual void GlowSlot14() {} virtual void GlowSlot15() {}
    virtual void GlowSlot16() {}
    virtual void ReleaseGlowObject(void* pObj); // slot 17 (+0x88)
};
extern IGlowResourceSystem* g_pGlowResourceSystem; // src: server.dll:0x1254468

class CCollisionProperty {
public:
    virtual void CollisionSlot0() {}
    virtual ~CCollisionProperty() {}
    uint64_t m_aCollisionFields[(0xa8 - 8) / 8];
};
static_assert(sizeof(CCollisionProperty) == 0xa8, "CCollisionProperty size");

class CGlowProperty {
public:
    virtual void GlowPropSlot0() {}
    virtual ~CGlowProperty() {
        if (m_bGlowing) {
            m_bGlowing = false;
        }
        void* pObjB = m_pGlowObjB;
        m_pGlowObjB = nullptr;
        if (pObjB) {
            g_pGlowResourceSystem->ReleaseGlowObject(pObjB);
        }
        void* pObjA = m_pGlowObjA;
        m_pGlowObjA = nullptr;
        if (pObjA) {
            g_pGlowResourceSystem->ReleaseGlowObject(pObjA);
        }
    }

    uint64_t m_aGlowPrefix[3];
    void* m_pGlowObjA;
    void* m_pGlowObjB;
    uint64_t m_aGlowMid[2];
    bool m_bGlowFlag40;
    bool m_bGlowing;
    uint64_t m_aGlowExtra[2];
};

class CBaseEntity {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CBaseModelEntity : public CBaseEntity {
public:
    virtual ~CBaseModelEntity() {}

    uint64_t m_aModelPrefix[(0x4a8 - 0x440) / 8];
    CCollisionProperty m_Collision;
    CGlowProperty m_Glow;
    uint64_t m_aModelSuffix[(0x638 - 0x5a8) / 8];
};
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

// ============================================================================
// 1. server.dll:0x93b060 (1,671 B) — CSceneEntity::~CSceneEntity()
// ============================================================================
class IChoreoEventCallback {
public:
    virtual void ChoreoCallbackSlot0() {}
};

class CChoreoScene {
public:
    virtual void SceneSlot0() {}
    virtual ~CChoreoScene() {}
};

class CSceneEntity : public CBaseEntity, public IChoreoEventCallback {
public:
    uint64_t m_aScenePrefix[(0x4f0 - 0x448) / 8]; // +0x448..+0x4ef
    CUtlVector<int32_t> m_vecActorList;           // +0x4f0
    CUtlVector<int32_t> m_vecRemoveList;          // +0x508
    uint64_t m_aSceneGap[2];                      // +0x520..+0x52f
    CEntityIOOutput m_OnStart;                    // +0x530
    CEntityIOOutput m_OnCompletion;               // +0x558
    CEntityIOOutput m_OnCanceled;                 // +0x580
    CEntityIOOutput m_OnPaused;                   // +0x5a8
    CEntityIOOutput m_OnResumed;                  // +0x5d0
    CEntityIOOutput m_OnTrigger1;                 // +0x5f8
    CEntityIOOutput m_OnTrigger2;                 // +0x620
    CEntityIOOutput m_OnTrigger3;                 // +0x648
    CEntityIOOutput m_OnTrigger4;                 // +0x670
    CEntityIOOutput m_OnTrigger5;                 // +0x698
    CEntityIOOutput m_OnTrigger6;                 // +0x6c0
    CEntityIOOutput m_OnTrigger7;                 // +0x6e8
    CEntityIOOutput m_OnTrigger8;                 // +0x710
    CEntityIOOutput m_OnTrigger9;                 // +0x738
    CEntityIOOutput m_OnTrigger10;                // +0x760
    CEntityIOOutput m_OnTrigger11;                // +0x788
    CEntityIOOutput m_OnTrigger12;                // +0x7b0
    CEntityIOOutput m_OnTrigger13;                // +0x7d8
    CEntityIOOutput m_OnTrigger14;                // +0x800
    CEntityIOOutput m_OnTrigger15;                // +0x828
    CEntityIOOutput m_OnTrigger16;                // +0x850
    uint64_t m_aSceneMid[2];                      // +0x878..+0x887
    CUtlVector<int32_t> m_vecEvents;              // +0x888
    CUtlVector<int32_t> m_vecQueuedScenes;        // +0x8a0
    uint64_t m_aSceneMetadata[4];                 // +0x8b8..+0x8d7
    CChoreoScene* m_pChoreoScene;                 // +0x8d8

    virtual ~CSceneEntity();
};
static_assert(offsetof(CSceneEntity, m_vecActorList) == 0x4f0, "m_vecActorList");
static_assert(offsetof(CSceneEntity, m_OnStart) == 0x530, "m_OnStart");
static_assert(offsetof(CSceneEntity, m_vecEvents) == 0x888, "m_vecEvents");
static_assert(offsetof(CSceneEntity, m_pChoreoScene) == 0x8d8, "m_pChoreoScene");

CSceneEntity::~CSceneEntity()
{
    delete m_pChoreoScene;
    m_pChoreoScene = nullptr;
}

// ============================================================================
// 2. server.dll:0x316ab0 (1,582 B) — CDAC_Ability_Compound::~CDAC_Ability_Compound()
// ============================================================================
class CAbilityMemberA {
public:
    ~CAbilityMemberA(); // src: server.dll:0x1f3230
    uint64_t m_aMemberAFields[5];
};
static_assert(sizeof(CAbilityMemberA) == 0x28, "CAbilityMemberA size");

class CAbilityMemberB {
public:
    ~CAbilityMemberB(); // src: server.dll:0x1f5220
    uint64_t m_aMemberBFields[7];
};
static_assert(sizeof(CAbilityMemberB) == 0x38, "CAbilityMemberB size");

struct CAbilityLinkList;
struct CAbilityLinkNode {
    CAbilityLinkNode* m_pNext;  // +0x00
    CAbilityLinkNode* m_pPrev;  // +0x08
    CAbilityLinkList* m_pOwner; // +0x10
    uint64_t m_ullReserved;     // +0x18
    ~CAbilityLinkNode();
};
struct CAbilityLinkList {
    uint64_t m_ullListHeader;
    CAbilityLinkNode* m_pHead; // +0x08
};
inline CAbilityLinkNode::~CAbilityLinkNode()
{
    if (m_pOwner) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext) {
                m_pNext->m_pPrev = m_pPrev;
            }
        } else if (m_pOwner->m_pHead == this) {
            CAbilityLinkNode* pNext = m_pNext;
            m_pOwner->m_pHead = pNext;
            if (pNext) {
                pNext->m_pPrev = nullptr;
            }
        }
        m_pPrev = nullptr;
        m_pNext = nullptr;
        m_pOwner = nullptr;
    }
}
static_assert(sizeof(CAbilityLinkNode) == 0x20, "CAbilityLinkNode size");

class CDAC_Ability : public CBaseEntity {
public:
    uint64_t m_aAbilityPrefix[(0x490 - 0x440) / 8]; // +0x440..+0x48f
    CAbilityMemberA m_MemberA1;                     // +0x490..+0x4b7
    CAbilityMemberA m_MemberA2;                     // +0x4b8..+0x4df
    CAbilityMemberB m_MemberB;                      // +0x4e0..+0x517
    CAbilityLinkNode m_LinkNode;                    // +0x518..+0x537

    virtual ~CDAC_Ability() {}
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

class CDAC_Ability_Compound : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecField0;                // +0x538
    CUtlVector<int32_t> m_vecField1;                // +0x550
    CUtlVector<int32_t> m_vecField2;                // +0x568
    CUtlVector<int32_t> m_vecField3;                // +0x580
    CUtlVector<int32_t> m_vecField4;                // +0x598
    CUtlVector<int32_t> m_vecField5;                // +0x5b0
    CUtlVector<int32_t> m_vecField6;                // +0x5c8
    CUtlVector<int32_t> m_vecField7;                // +0x5e0
    CUtlVector<int32_t> m_vecField8;                // +0x5f8
    CUtlVector<int32_t> m_vecField9;                // +0x610
    CUtlVector<int32_t> m_vecField10;               // +0x628
    uint64_t m_aCompoundGap[4];                     // +0x640..+0x65f
    CUtlVectorFixedGrowable<int32_t, 10> m_vecFixed;// +0x660

    virtual ~CDAC_Ability_Compound() = default;
};
static_assert(offsetof(CDAC_Ability_Compound, m_vecField0) == 0x538, "m_vecField0");
static_assert(offsetof(CDAC_Ability_Compound, m_vecFixed) == 0x660, "m_vecFixed");

// ============================================================================
// 3. server.dll:0x764f00 (934 B) — CEntityModelVectors::~CEntityModelVectors()
// ============================================================================
class CEntityModelVectors : public CBaseEntity {
public:
    uint64_t m_aVecPrefix[2];            // +0x440..+0x44f
    CUtlVector<int32_t> m_vecGroup0;     // +0x450
    uint64_t m_aVecGap[3];               // +0x468..+0x47f
    CServerStrongHandle m_hResource;     // +0x480
    CUtlVector<int32_t> m_vecGroup1;     // +0x488
    CUtlVector<int32_t> m_vecGroup2;     // +0x4a0
    CUtlVector<int32_t> m_vecGroup3;     // +0x4b8
    CUtlVector<int32_t> m_vecGroup4;     // +0x4d0
    CUtlVector<int32_t> m_vecGroup5;     // +0x4e8
    CUtlVector<int32_t> m_vecGroup6;     // +0x500

    virtual ~CEntityModelVectors() = default;
};
static_assert(offsetof(CEntityModelVectors, m_vecGroup0) == 0x450, "m_vecGroup0");
static_assert(offsetof(CEntityModelVectors, m_hResource) == 0x480, "m_hResource");
static_assert(offsetof(CEntityModelVectors, m_vecGroup6) == 0x500, "m_vecGroup6");

// ============================================================================
// 4. server.dll:0x3b1d40 (603 B, /GL) — CEnvCombinedLightProbeVolume
// ============================================================================
class IToolObject {
public:
    virtual void ToolObjSlot0() {}
    virtual ~IToolObject() {}
};

class CBaseCubemap : public IToolObject {
public:
    virtual ~CBaseCubemap() {}
    uint64_t m_ullCubemapHeader;
    CServerStrongHandle m_hCubemapTexture;
    uint64_t m_aCubemapBody[(0x520 - 0x458) / 8];
};
static_assert(sizeof(CBaseCubemap) == 0xe0, "CBaseCubemap size");

class CBaseLightProbeVolume {
public:
    virtual void ProbeSlot0() {}
    virtual ~CBaseLightProbeVolume(); // src: server.dll:0x3b5e90
    uint64_t m_aProbeFields[(0x14e8 - 0x520 - 8) / 8];
};
static_assert(sizeof(CBaseLightProbeVolume) == 0xfc8, "CBaseLightProbeVolume size");

class CEnvCombinedLightProbeVolume : public CBaseEntity,
                                     public CBaseCubemap,
                                     public CBaseLightProbeVolume {
public:
    CServerStrongHandle m_hProbeTex0;  // +0x14e8
    uint64_t m_ullProbeGap;            // +0x14f0
    CServerStrongHandle m_hProbeTex1;  // +0x14f8
    CServerStrongHandle m_hProbeTex2;  // +0x1500
    CServerStrongHandle m_hProbeTex3;  // +0x1508

    virtual ~CEnvCombinedLightProbeVolume();
};
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_hProbeTex0) == 0x14e8, "m_hProbeTex0");
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_hProbeTex3) == 0x1508, "m_hProbeTex3");

CEnvCombinedLightProbeVolume::~CEnvCombinedLightProbeVolume() {}

// ============================================================================
// 5. server.dll:0x9313d0 (275 B) — CModelStrongHandleEntity
// ============================================================================
class IWatcherCallback {
public:
    virtual void WatcherSlot0() {}
    virtual ~IWatcherCallback() {}
};

class CModelStrongHandleEntity : public CBaseModelEntity, public IWatcherCallback {
public:
    uint64_t m_aModelHandlePrefix[(0x668 - 0x640) / 8]; // +0x640..+0x667
    CServerStrongHandle m_hMaterial;                    // +0x668

    virtual ~CModelStrongHandleEntity() = default;
};
static_assert(offsetof(CModelStrongHandleEntity, m_hMaterial) == 0x668, "m_hMaterial");

// ============================================================================
// 6. server.dll:0x3e12e0 (261 B) — CModelSpriteEntity
// ============================================================================
class CModelSpriteEntity : public CBaseModelEntity {
public:
    CServerStrongHandle m_hSpriteMaterial; // +0x638

    virtual ~CModelSpriteEntity() = default;
};
static_assert(offsetof(CModelSpriteEntity, m_hSpriteMaterial) == 0x638, "m_hSpriteMaterial");

// ============================================================================
// 7. server.dll:0x95ad80 (219 B) — CSoundEventEntityBase
// ============================================================================
class CSoundEventParamVec {
public:
    void RemoveAllElements(); // src: server.dll:0x09a860
    ~CSoundEventParamVec() {
        RemoveAllElements();
    }

    int32_t m_Size;
    uint32_t m_nReserved;
    CUtlMemory<int32_t> m_Memory;
};
static_assert(sizeof(CSoundEventParamVec) == 0x18, "CSoundEventParamVec size");

class CSoundEventEntityBase : public CBaseEntity {
public:
    uint64_t m_aSoundPrefix[5];           // +0x440..+0x467
    CEntityIOOutput m_OnSoundStart;       // +0x468
    CEntityIOOutput m_OnSoundFinished;    // +0x490
    CSoundEventParamVec m_vecSoundParams; // +0x4b8

    virtual ~CSoundEventEntityBase() = default;
};
static_assert(offsetof(CSoundEventEntityBase, m_OnSoundStart) == 0x468, "m_OnSoundStart");
static_assert(offsetof(CSoundEventEntityBase, m_vecSoundParams) == 0x4b8, "m_vecSoundParams");

void ConstructWave25Entities(void* pMem)
{
    new (pMem) CDAC_Ability_Compound();
    new (pMem) CEntityModelVectors();
    new (pMem) CModelStrongHandleEntity();
    new (pMem) CModelSpriteEntity();
    new (pMem) CSoundEventEntityBase();
}
