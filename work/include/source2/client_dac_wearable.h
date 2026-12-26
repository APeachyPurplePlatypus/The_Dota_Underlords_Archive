#pragma once
// src: RTTI (.?AVC_DAC_Wearable@@, .?AVC_EconWearable@@ in client.dll)
//      schema (work/schemas/client.dll.json C_DAC_Wearable, sizeof 3120, 6 fields)
// Canonical Source 2 C_DAC_Wearable header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct CDacWearableThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

class IDacWearableParentEntity {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81();
    virtual bool IsParentWearableVisible(); // slot 82 (+0x290)
};

extern CDacWearableThinkList g_DacWearableThinkList; // src: client.dll:0x10bda30

extern uint32_t DacWearable_GetModelFlags(void* pModel); // src: client.dll:0xaef220
extern void DacWearable_ClientThinkThunk();              // src: client.dll:0x08fbfc

// src: guess - two owned allocations following the combiner list (0x631d80).
struct WearableMaterialOverride_t;
struct WearableMaterialParams;
extern void DestructWearableMaterialParams(WearableMaterialParams* pParams); // client.dll:0x08fea0

class C_DAC_Wearable : public C_EconWearable {
public:
    bool m_bOwnerModelChanged;                  // +0x0bf8 (3064)
    bool m_bIsGeneratingEconItem;               // +0x0bf9 (3065)
    bool m_bIsItemVisibleOnGeneratedEntity;     // +0x0bfa (3066)
    uint8_t m_nAlignBFB;                        // +0x0bfb
    float m_fZDelta;                            // +0x0bfc (3068)
    CUtlVectorRaw m_combinerMaterialOverrideList; // +0x0c00
    CUtlVector<WearableMaterialOverride_t*>* m_pMaterialOverrides; // +0x0c18
    WearableMaterialParams* m_pMaterialParams; // +0x0c20
    int64_t m_nOwnerRank;                       // +0x0c28 (3112)

    void UpdateOnRemove(); // slot 10, client.dll:0x631d80
    void AttachToOwner(C_BaseEntity* pOwner); // guess: name; client.dll:0x6325f0, called directly at 0x6219c7; the steps of the public SDK's CEconWearable::Equip
    void UpdateWearableVisibility();            // src: client.dll:0x631660
    bool BaseShouldDrawWearable();              // src: client.dll:0x631990

    void OnPostDataChanged(uint32_t nUpdateType); // src: client.dll:0x631520
    void OnRenderVisibilityChanged();             // src: client.dll:0x6315c0
    bool ShouldDrawWearable();                    // src: client.dll:0x631d20
    void SetWearableModel(WearableModelArg_t arg1, WearableModelArg_t arg2); // slot 205: client.dll:0x6318b0
};
static_assert(offsetof(C_DAC_Wearable, m_bOwnerModelChanged) == 0xbf8, "C_DAC_Wearable::m_bOwnerModelChanged");
static_assert(offsetof(C_DAC_Wearable, m_combinerMaterialOverrideList) == 0xc00, "C_DAC_Wearable::m_combinerMaterialOverrideList");
static_assert(offsetof(C_DAC_Wearable, m_pMaterialOverrides) == 0xc18, "C_DAC_Wearable::m_pMaterialOverrides");
static_assert(offsetof(C_DAC_Wearable, m_pMaterialParams) == 0xc20, "C_DAC_Wearable::m_pMaterialParams");
static_assert(offsetof(C_DAC_Wearable, m_nOwnerRank) == 0xc28, "C_DAC_Wearable::m_nOwnerRank");
static_assert(sizeof(C_DAC_Wearable) == 3120, "C_DAC_Wearable size");
