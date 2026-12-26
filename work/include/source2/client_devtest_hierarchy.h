#pragma once
// src: schema (work/schemas/client.dll.json: C_DevtestHierarchy sizeof 0xb80 [19 fields])
//      RTTI (.?AVC_DevtestHierarchy@@)
//      str "OnBreak" @ 0xd9eb88
// Canonical Source 2 C_DevtestHierarchy header (reads client_props.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_props.h"
#include "interfaces/iscenesystem.h"

#include "studio_sequence.h" // HSequence: the one 4-byte sequence handle (was the private CHierarchyHSequence)

class IHierarchyEngineTime {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual float GetLastTimeStamp(); // slot 23 (+0xb8)
};

class IHierarchyAnimController {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void PreDataUpdate(C_BaseEntity* pOwner, int32_t nUpdateType); // slot 9 (+0x48)

    CSkeletonInstance* m_pSkeleton;   // +0x008
    uint8_t m_Opaque10[0x350];        // +0x010..+0x360 // RULE-EXCEPTION: filler-member, opaque C_BaseAnimatingController body before anim graph ptr (+0x360)
    void* m_pAnimGraph;               // +0x360
};
static_assert(offsetof(IHierarchyAnimController, m_pSkeleton) == 0x08, "IHierarchyAnimController::m_pSkeleton");
static_assert(offsetof(IHierarchyAnimController, m_pAnimGraph) == 0x360, "IHierarchyAnimController::m_pAnimGraph");

struct CHierarchyGlowOverlay {
    CSceneObject* m_pOverlayA; // +0x610 in C_BaseModelEntity
    CSceneObject* m_pOverlayB; // +0x618 in C_BaseModelEntity
};

class IHierarchySoundTokenMgr {
public:
    virtual uint16_t CreateSoundToken(int32_t nEntIndex); // slot 0 (+0x00)
    virtual void v01(); virtual void v02();
    virtual uint8_t GetTokenState(uint16_t nToken); // slot 3 (+0x18), src: client.dll:0x81d2d0 guess: name
};

class IHierarchyPhysicsGroup {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual int32_t GetBodyCount();            // slot 12 (+0x60)
    virtual void v13();
    virtual void* GetBodyObject(int32_t nIdx); // slot 14 (+0x70)
};

extern IHierarchyEngineTime* g_pHierarchyEngineTime;      // src: client.dll:0x118e828
extern IHierarchySoundTokenMgr g_HierarchySoundTokenMgr;  // src: client.dll:0x10bd940

extern void Hierarchy_EnsureEntityIO(C_BaseEntity* pEnt, int32_t nFlags); // src: client.dll:0xa67610
extern void Hierarchy_FireEntityIO(C_BaseEntity* pEnt, void* pUnused, const char* pszOutput, void* pArg3, uint64_t hActivator); // src: client.dll:0xa670a0
extern bool Hierarchy_PreDataChangeEvent(C_BaseEntity* pEnt, int32_t nUpdateType, uint64_t* pEventRef); // src: client.dll:0x81c820
extern void Hierarchy_EntityOnDormantStateChanged(CEntityInstance* pEnt, int nOldState, int nNewState); // src: client.dll:0xa68700
extern void Hierarchy_MarkCollisionDirty(C_BaseEntity* pEnt); // src: client.dll:0x261ef0
extern void Hierarchy_UpdateParticles(void* pParticles, bool bDestroyed); // src: client.dll:0xbc3de0
extern void Hierarchy_ResetMuzzleFlash(C_BaseAnimating* pEnt, int32_t nMode); // src: client.dll:0x5ea1f0
extern HSequence* Hierarchy_SelectWeightedSequenceModel(HSequence* pOut, void* pModel, int32_t nActivity, void* pMod, int32_t nSeed); // src: client.dll:0xaf1690

class C_DevtestHierarchy : public C_DynamicProp {
public:
    Vector m_vRotationAxis;             // +0x0b18
    float m_flRotationSpeed;            // +0x0b24
    int32_t m_nTestMode;                // +0x0b28
    CBaseHandle m_hChild;               // +0x0b2c
    uint32_t m_attachName;              // +0x0b30
    Vector m_vDynamicAttachOffset;      // +0x0b34
    int32_t m_nDynamicResetCount;       // +0x0b40
    int32_t m_nDynamicDetachCount;      // +0x0b44
    bool m_bChildIsDynamic;             // +0x0b48
    bool m_bCreateChildSideChild;       // +0x0b49 (schema span 3 B)
    uint8_t m_nChildAlign[2];           // +0x0b4a..+0x0b4c
    uint32_t m_alternateAttachName;     // +0x0b4c
    uint64_t m_hAlternateParent;        // +0x0b50
    uint64_t m_hAlternateModel;         // +0x0b58
    uint64_t m_hOriginalModel;          // +0x0b60
    uint64_t m_hClientSideChildModel;   // +0x0b68
    float m_flEntityStartTime;          // +0x0b70
    int32_t m_nTestIndex;               // +0x0b74
    int32_t m_nCurrType;                // +0x0b78
    int32_t m_nCurrentModel;            // +0x0b7c
};
static_assert(offsetof(C_DevtestHierarchy, m_vRotationAxis) == 0xb18, "C_DevtestHierarchy::m_vRotationAxis");
static_assert(offsetof(C_DevtestHierarchy, m_vDynamicAttachOffset) == 0xb34, "C_DevtestHierarchy::m_vDynamicAttachOffset");
static_assert(offsetof(C_DevtestHierarchy, m_hAlternateParent) == 0xb50, "C_DevtestHierarchy::m_hAlternateParent");
static_assert(offsetof(C_DevtestHierarchy, m_nCurrentModel) == 0xb7c, "C_DevtestHierarchy::m_nCurrentModel");
static_assert(sizeof(C_DevtestHierarchy) == 0xb80, "C_DevtestHierarchy size");
