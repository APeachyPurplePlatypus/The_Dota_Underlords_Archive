// src: server.dll Entity Destructors Wave 24 (8 canonical 14.29.30148 funcs = 3,338 B):
//      0x7c5c80 CBaseCombatWeapon::~CBaseCombatWeapon (712 B)
//      0x8702f0 CItemGeneric::~CItemGeneric (598 B)
//      0x3b75b0 CEnvLightProbeVolume::~CEnvLightProbeVolume (375 B)
//      0x7f4310 CBaseBeamEntity::~CBaseBeamEntity (354 B)
//      0x83f820 CFuncAreaPortalBase::~CFuncAreaPortalBase (352 B)
//      0x94ed90 CSoundOpvarSetPointEntity::~CSoundOpvarSetPointEntity (337 B)
//      0x905a10 CPointTemplate::~CPointTemplate (329 B)
//      0x3b4550 CEnvCubemap::~CEnvCubemap (281 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlvector.h"

// ============================================================================
// External systems & shared base classes
// ============================================================================
typedef CStrongHandle<InfoForResourceTypeIMaterial2> CServerStrongHandle;

template <typename T>
struct EntityListElem_t {
    T m_Element;
    uint16_t m_Previous;
    uint16_t m_Next;
};

template <typename T>
class CEntityLinkedList {
public:
    typedef EntityListElem_t<T> Elem_t;

    bool IsInList(uint16_t elem) const {
        if (static_cast<intptr_t>(elem) >= static_cast<intptr_t>(m_nAllocationCount))
            return false;
        if (elem > m_LastAlloc)
            return false;
        return m_pMemory[elem].m_Previous != elem;
    }

    void Unlink(uint16_t elem) {
        if (IsInList(elem)) {
            Elem_t& internalElem = m_pMemory[elem];
            if (internalElem.m_Previous != 0xffffu)
                m_pMemory[internalElem.m_Previous].m_Next = internalElem.m_Next;
            else
                m_Head = internalElem.m_Next;
            if (internalElem.m_Next != 0xffffu)
                m_pMemory[internalElem.m_Next].m_Previous = internalElem.m_Previous;
            else
                m_Tail = internalElem.m_Previous;
            internalElem.m_Next = elem;
            internalElem.m_Previous = elem;
            --m_ElementCount;
        }
    }

    void Remove(uint16_t elem) {
        Unlink(elem);
        m_pMemory[elem].m_Next = m_FirstFree;
        m_FirstFree = elem;
    }

    void FindAndRemove(T target) {
        for (uint16_t i = m_Head; i != 0xffffu; i = m_pMemory[i].m_Next) {
            if (m_pMemory[i].m_Element == target) {
                Remove(i);
                return;
            }
        }
    }

    Elem_t* m_pMemory;          // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c
    uint16_t m_Head;            // +0x10
    uint16_t m_Tail;            // +0x12
    uint16_t m_FirstFree;       // +0x14
    uint16_t m_ElementCount;    // +0x16
    uint16_t m_NumAlloced;      // +0x18
    uint16_t m_LastAlloc;       // +0x1a
};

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

class CBaseAnimating {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseAnimating(); // src: server.dll:0x430b80

    uint64_t m_aAnimFields[(0x7a0 - 8) / 8];
};
static_assert(sizeof(CBaseAnimating) == 0x7a0, "CBaseAnimating size");

class IAttachmentOverride {
public:
    virtual void AttachSlot0() {}
};

// ============================================================================
// 1. server.dll:0x7c5c80 (712 B) — CBaseCombatWeapon::~CBaseCombatWeapon()
// ============================================================================
class CBaseCombatWeapon;
extern CEntityLinkedList<CBaseCombatWeapon*> g_AllWeaponsList; // src: server.dll:0x11f82e8

class CBaseCombatWeapon : public CBaseAnimating, public IAttachmentOverride {
public:
    uint64_t m_aWeaponPrefix[(0x7c0 - 0x7a8) / 8]; // +0x7a8..+0x7bf
    CServerStrongHandle m_hViewModel;              // +0x7c0
    CServerStrongHandle m_hWorldModel;             // +0x7c8
    uint64_t m_aWeaponMid[(0x868 - 0x7d0) / 8];    // +0x7d0..+0x867
    CEntityIOOutput m_OnPlayerUse;                 // +0x868
    CEntityIOOutput m_OnPlayerPickup;              // +0x890
    CEntityIOOutput m_OnNPCPickup;                 // +0x8b8
    CEntityIOOutput m_OnCacheInteraction;          // +0x8e0

    virtual ~CBaseCombatWeapon();
};
static_assert(offsetof(CBaseCombatWeapon, m_hViewModel) == 0x7c0, "m_hViewModel");
static_assert(offsetof(CBaseCombatWeapon, m_OnPlayerUse) == 0x868, "m_OnPlayerUse");

CBaseCombatWeapon::~CBaseCombatWeapon()
{
    g_AllWeaponsList.FindAndRemove(this);
}

// ============================================================================
// 2. server.dll:0x8702f0 (598 B) — CItemGeneric::~CItemGeneric()
// ============================================================================
class CItemBase {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CItemBase(); // src: server.dll:0x872bf0

    uint64_t m_aItemFields[(0x898 - 8) / 8];
};
static_assert(sizeof(CItemBase) == 0x898, "CItemBase size");

class CItemGeneric : public CItemBase {
public:
    CServerStrongHandle m_hAmbientSound;     // +0x898
    uint64_t m_aItemGapA[3];                 // +0x8a0..+0x8b7
    CServerStrongHandle m_hPickupParticle;   // +0x8b8
    uint64_t m_aItemGapB[2];                 // +0x8c0..+0x8cf
    CServerStrongHandle m_hSpawnParticle;    // +0x8d0
    uint64_t m_aItemGapC[4];                 // +0x8d8..+0x8f7
    CEntityIOOutput m_OnTriggerTouch;        // +0x8f8
    CEntityIOOutput m_OnTriggerStartTouch;   // +0x920
    CEntityIOOutput m_OnTriggerEndTouch;     // +0x948
    CEntityIOOutput m_OnUse;                 // +0x970
    CEntityIOOutput m_OnTimedOut;            // +0x998

    virtual ~CItemGeneric() = default;
};
static_assert(offsetof(CItemGeneric, m_hAmbientSound) == 0x898, "m_hAmbientSound");
static_assert(offsetof(CItemGeneric, m_hPickupParticle) == 0x8b8, "m_hPickupParticle");
static_assert(offsetof(CItemGeneric, m_hSpawnParticle) == 0x8d0, "m_hSpawnParticle");
static_assert(offsetof(CItemGeneric, m_OnTriggerTouch) == 0x8f8, "m_OnTriggerTouch");

// ============================================================================
// 3. server.dll:0x3b75b0 (375 B) — CEnvLightProbeVolume::~CEnvLightProbeVolume()
// ============================================================================
class CBaseLightProbeVolume {
public:
    virtual void ToolSlot0() {}
    virtual ~CBaseLightProbeVolume(); // src: server.dll:0x3b5e90
    uint64_t m_aProbeFields[(0x1400 - 0x440 - 8) / 8];
};
static_assert(sizeof(CBaseLightProbeVolume) == 0xfc0, "CBaseLightProbeVolume size");

class CEnvLightProbeVolume : public CBaseEntity, public CBaseLightProbeVolume {
public:
    CServerStrongHandle m_hIrradianceTexture;   // +0x1400
    CServerStrongHandle m_hDirectLightTexture;  // +0x1408
    CServerStrongHandle m_hLightCookieTexture;  // +0x1410

    virtual ~CEnvLightProbeVolume();
};
static_assert(offsetof(CEnvLightProbeVolume, m_hIrradianceTexture) == 0x1400, "m_hIrradianceTexture");

CEnvLightProbeVolume::~CEnvLightProbeVolume() {}

// ============================================================================
// 4. server.dll:0x7f4310 (354 B) — CBaseBeamEntity::~CBaseBeamEntity()
// ============================================================================
class CBaseBeamEntity : public CBaseModelEntity {
public:
    uint64_t m_aBeamPrefix[3];        // +0x638..+0x64f
    CServerStrongHandle m_hSpriteMat; // +0x650
    CServerStrongHandle m_hHaloMat;   // +0x658

    virtual ~CBaseBeamEntity() = default;
};
static_assert(offsetof(CBaseBeamEntity, m_hSpriteMat) == 0x650, "m_hSpriteMat");

// ============================================================================
// 5. server.dll:0x83f820 (352 B) — CFuncAreaPortalBase::~CFuncAreaPortalBase()
// ============================================================================
class CFuncAreaPortalBase;
extern CEntityLinkedList<CFuncAreaPortalBase*> g_AreaPortalList; // src: server.dll:0x11f88c0

class CFuncAreaPortalBase : public CBaseModelEntity {
public:
    uint64_t m_ullPortalHeader;    // +0x638
    uint16_t m_nPortalListIndex;   // +0x640

    virtual ~CFuncAreaPortalBase();
};
static_assert(offsetof(CFuncAreaPortalBase, m_nPortalListIndex) == 0x640, "m_nPortalListIndex");

CFuncAreaPortalBase::~CFuncAreaPortalBase()
{
    g_AreaPortalList.Remove(m_nPortalListIndex);
}

// ============================================================================
// 6. server.dll:0x94ed90 (337 B) — CSoundOpvarSetPointEntity::~CSoundOpvarSetPointEntity()
// ============================================================================
class CSoundOpvarSetPointEntity : public CBaseEntity {
public:
    CEntityIOOutput m_OnEnter;              // +0x440
    CEntityIOOutput m_OnExit;               // +0x468
    uint64_t m_aOpvarMid[2];                // +0x490..+0x49f
    CUtlVector<int32_t> m_vecOpvarHandles;  // +0x4a0

    virtual ~CSoundOpvarSetPointEntity();
};
static_assert(offsetof(CSoundOpvarSetPointEntity, m_vecOpvarHandles) == 0x4a0, "m_vecOpvarHandles");

CSoundOpvarSetPointEntity::~CSoundOpvarSetPointEntity()
{
    m_vecOpvarHandles.Purge();
}

// ============================================================================
// 7. server.dll:0x905a10 (329 B) — CPointTemplate::~CPointTemplate()
// ============================================================================
class CPointTemplate : public CBaseEntity {
public:
    uint64_t m_aTemplatePrefix[4];          // +0x440..+0x45f
    CEntityIOOutput m_pOutputOnSpawned;     // +0x460
    uint64_t m_ullTemplateMid;              // +0x488
    CUtlVector<int32_t> m_vecTemplateIds;   // +0x490
    CUtlVector<int32_t> m_vecSpawnedEnts;   // +0x4a8

    virtual ~CPointTemplate();

    uint8_t m_aUnnamedTail[0x4d0 - 0x4c0]; // +0x4c0; src: size passed to operator delete at server.dll:0x9059d0
};
static_assert(offsetof(CPointTemplate, m_pOutputOnSpawned) == 0x460, "m_pOutputOnSpawned");
static_assert(offsetof(CPointTemplate, m_vecTemplateIds) == 0x490, "m_vecTemplateIds");
static_assert(offsetof(CPointTemplate, m_vecSpawnedEnts) == 0x4a8, "m_vecSpawnedEnts");

CPointTemplate::~CPointTemplate() {}

// ============================================================================
// 8. server.dll:0x3b4550 (281 B) — CEnvCubemap::~CEnvCubemap()
// ============================================================================
class IToolObject {
public:
    virtual void ToolObjSlot0() {}
    virtual ~IToolObject() {}
};

class CBaseCubemap : public IToolObject {
public:
    virtual ~CBaseCubemap() {}
    uint64_t m_ullCubemapHeader;               // +0x08 (+0x448 in CEnvCubemap)
    CServerStrongHandle m_hCubemapTexture;     // +0x10 (+0x450 in CEnvCubemap)
    uint64_t m_aCubemapBody[(0x520 - 0x458) / 8];
};
static_assert(offsetof(CBaseCubemap, m_hCubemapTexture) == 0x10, "m_hCubemapTexture");
static_assert(sizeof(CBaseCubemap) == 0xe0, "CBaseCubemap size");

class CEnvCubemap : public CBaseEntity, public CBaseCubemap {
public:
    CServerStrongHandle m_hEnvCubemapTexture;  // +0x520

    virtual ~CEnvCubemap();
};
static_assert(offsetof(CEnvCubemap, m_hEnvCubemapTexture) == 0x520, "m_hEnvCubemapTexture");

CEnvCubemap::~CEnvCubemap() {}

void ConstructWave24Entities(void* pMem)
{
    new (pMem) CItemGeneric();
    new (pMem) CBaseBeamEntity();
}
