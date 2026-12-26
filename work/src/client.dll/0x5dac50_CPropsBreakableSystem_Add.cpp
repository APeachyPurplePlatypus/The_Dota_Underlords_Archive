// src: RTTI .?AVCPropsBreakableSystem@@, public Source SDK 2013 props_shared.h (breakablepropparams_t); client.dll:0x5dac50 (715 B)
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/mathlib_types.h"
#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

class IPhysAggregateInstance;
struct InfoForResourceTypeCModel;

struct breakablepropparams_t {
    matrix3x4_t m_matTransform;        // +0x00 (guess: name; 48 B transform)
    Vector m_vecVelocity;              // +0x30 (guess: public SDK velocity)
    Vector m_vecAngularVelocity;       // +0x3c (guess: public SDK angularVelocity)
    Vector m_vecImpactPosition;        // +0x48 (guess: name)
    Vector m_vecDamagePosition;        // +0x54 (guess: name)
    float m_flImpactEnergyScale;       // +0x60 (guess: public SDK impactEnergyScale)
    bool m_bNoBurst;                   // +0x64 (guess: name)
    bool m_bUseDefaultBurst;           // +0x65 (guess: name)
    float m_flDefBurstScale;           // +0x68 (guess: public SDK defBurstScale)
    int32_t m_nDefCollisionGroup;      // +0x6c (guess: public SDK defCollisionGroup)
    int32_t m_nSkin;                   // +0x70 (guess: name)
    float m_flFadeMinDist;             // +0x74 (guess: name)
    float m_flFadeMaxDist;             // +0x78 (guess: name)
    float m_flFadeScale;               // +0x7c (guess: name)
    int32_t m_nRenderColor;            // +0x80 (guess: name)
    CUtlString m_sMaterialGroupName;   // +0x88 (guess: name)
    bool m_bHasOverrideColor;          // +0x90 (guess: name)
    float m_flOverrideScale;           // +0x94 (guess: name)
    int32_t m_nOverrideFlags;          // +0x98 (guess: name)
    int32_t m_nBreakableFlags;         // +0x9c (guess: name)
};
static_assert(offsetof(breakablepropparams_t, m_sMaterialGroupName) == 0x88, "breakablepropparams_t::m_sMaterialGroupName");
static_assert(sizeof(breakablepropparams_t) == 0xa0, "breakablepropparams_t size");

struct SymbolLargeId_t {
    intptr_t m_Id;
    SymbolLargeId_t() : m_Id(0) {}
    SymbolLargeId_t(intptr_t id) : m_Id(id) {}
    SymbolLargeId_t& operator=(const SymbolLargeId_t& other) {
        m_Id = other.m_Id;
        return *this;
    }
};

struct AttachStringToken_t {
    uint32_t m_nHashCode;
    AttachStringToken_t() : m_nHashCode(0) {}
    AttachStringToken_t(uint32_t h) : m_nHashCode(h) {}
};

struct PropBreakEvent_t {
    CWeakHandle<InfoForResourceTypeCModel> m_hModel; // +0x00
    IPhysAggregateInstance* m_pPhysics;              // +0x08
    breakablepropparams_t m_Params;                  // +0x10
    C_BaseEntity* m_pEntity;                         // +0xb0
    SymbolLargeId_t m_iszEntityName;                 // +0xb8
    C_BaseEntity* m_pParentEntity;                   // +0xc0
    AttachStringToken_t m_hParentAttachName;         // +0xc8
    int32_t m_nBreakMode;                            // +0xcc
};
static_assert(offsetof(PropBreakEvent_t, m_Params) == 0x10, "PropBreakEvent_t::m_Params");
static_assert(offsetof(PropBreakEvent_t, m_pEntity) == 0xb0, "PropBreakEvent_t::m_pEntity");
static_assert(sizeof(PropBreakEvent_t) == 0xd0, "PropBreakEvent_t size");

class IBreakableSystem {
public:
    virtual ~IBreakableSystem() {}
    virtual void ProcessQueue() = 0;
};

class CPropsBreakableSystem : public IBreakableSystem {
public:
    void ProcessQueue() override;
    void Add(CWeakHandle<InfoForResourceTypeCModel> hModel, IPhysAggregateInstance* pPhysics,
             const breakablepropparams_t& params, C_BaseEntity* pEntity, int nBreakMode);

    CUtlVector<PropBreakEvent_t> m_Events; // +0x08
};
static_assert(sizeof(CPropsBreakableSystem) == 0x20, "CPropsBreakableSystem size");

void CPropsBreakableSystem::Add(CWeakHandle<InfoForResourceTypeCModel> hModel, IPhysAggregateInstance* pPhysics,
                                const breakablepropparams_t& params, C_BaseEntity* pEntity, int nBreakMode) {
    PropBreakEvent_t* pEvent = m_Events.AddToTailGetPtr();
    pEvent->m_hModel = hModel;
    pEvent->m_pPhysics = pPhysics;
    pEvent->m_Params = params;
    pEvent->m_pEntity = pEntity;
    pEvent->m_iszEntityName = pEntity ? SymbolLargeId_t(reinterpret_cast<intptr_t>(pEntity->m_pEntity->m_name)) : SymbolLargeId_t();
    pEvent->m_nBreakMode = nBreakMode;
    if (nBreakMode == 3) {
        CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
        pEvent->m_pParentEntity = pParent ? static_cast<C_BaseEntity*>(pParent->m_pOwner) : nullptr;
        pEvent->m_hParentAttachName = pEntity->m_pGameSceneNode->m_hierarchyAttachName.m_Index;
    } else {
        pEvent->m_pParentEntity = nullptr;
        pEvent->m_hParentAttachName = 0;
    }
}
