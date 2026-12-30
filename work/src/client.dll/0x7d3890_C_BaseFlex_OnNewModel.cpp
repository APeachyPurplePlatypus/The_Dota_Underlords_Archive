// src: RTTI (.?AVC_BaseFlex@@ / .?AVC_BaseAttributableItem@@ vtable slot 205, client.dll:0x7d3890, 636 B, 5-chunk CHAININFO);
//      public Source SDK c_baseflex.cpp C_BaseFlex::OnNewModel;
//      SetFlexWeight inline pattern from work/src/client.dll/0x2640d0_C_BaseFlex_SetFlexWeight.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"
#include "source2/interfaces/ianimationsystem.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/convar.h"
#include <string.h>

// src: guess - SDK flex controller name and type, limits read by client.dll:0x2640d0 and 0x7d3890.
struct mstudioflexcontroller_t {
    const char* name;
    const char* type;
    float min;
    float max;
};
static_assert(offsetof(mstudioflexcontroller_t, min) == 0x10, "flex range");

extern void BaseAnimating_OnNewModel(C_BaseAnimating* pEnt, WearableModelArg_t a, WearableModelArg_t b); // src: client.dll:0x5e6cf0
extern int32_t GetModelFlexControllerCount(void* pModel, int32_t nArg);                                  // src: client.dll:0xaec3d0
extern const mstudioflexcontroller_t* GetFlexController(const CStudioHdr* pModel, int index);            // src: client.dll:0xaed1f0
extern int32_t GetFlexControllerGlobalIndex(const CStudioHdr* pModel, int index);                        // src: client.dll:0xaed260 guess: name
extern int32_t GetModelFlexCount(const CStudioHdr* pModel);                                              // src: client.dll:0xaee530 guess: name
extern void SetFlexControllerGlobalIndex(CStudioHdr* pModel, int index, int globalIndex);                // src: client.dll:0xaee700 guess: name

static bool IsFiniteWeight(float weight) {
    return IsFinite(weight);
}

void C_BaseFlex::SetFlexWeight(int iController, float flWeight) {
    if (iController < 0)
        return;

    CSkeletonInstance* pSkeleton = m_pGameSceneNode->GetSkeletonInstance();
    void** ppModel = static_cast<void**>(pSkeleton->m_modelState.m_hModel);
    if (!ppModel || !*ppModel || iController >= GetModelFlexControllerCount(*ppModel, 1))
        return;

    CStudioHdr* pStudioHdr = GetModelPtr();
    if (!pStudioHdr)
        return;

    const mstudioflexcontroller_t* pController = GetFlexController(pStudioHdr, iController);
    float value = flWeight;
    if (pController->max != pController->min) {
        value = (value - pController->min) / (pController->max - pController->min);
        if (value > 1.0f)
            value = 1.0f;
        else if (value < 0.0f)
            value = 0.0f;
    }
    if (!IsFiniteWeight(value))
        value = 0.5f;

    auto& weights = *reinterpret_cast<CUtlVector<float>*>(m_flexWeight);
    if (memcmp(&weights[iController], &value, sizeof(value)) != 0)
        weights[iController] = value;
}

void C_BaseFlex::OnNewModel(WearableModelArg_t a, WearableModelArg_t b) {
    BaseFlexPostDataA();

    CSkeletonInstance* pSkeleton = m_pGameSceneNode->GetSkeletonInstance();
    void** ppModel = static_cast<void**>(pSkeleton->m_modelState.m_hModel);
    int nFlexCount = (ppModel && *ppModel) ? GetModelFlexControllerCount(*ppModel, 1) : 0;

    BaseAnimating_OnNewModel(this, a, b);

    if (m_bResetFlexWeightsOnModelChange[0]) {
        for (int i = 0; i < nFlexCount; ++i) {
            SetFlexWeight(i, 0.0f);
        }
    }

    BaseFlexPostDataB();

    CStudioHdr* pStudioHdr = GetModelPtr();
    if (pStudioHdr) {
        for (int i = 0; i < GetModelFlexCount(pStudioHdr); ++i) {
            if (GetFlexControllerGlobalIndex(pStudioHdr, i) == -1) {
                const mstudioflexcontroller_t* pController = GetFlexController(pStudioHdr, i);
                const char* pszName = pController->name ? pController->name : "";
                int nGlobal = g_pAnimationSystem->LookupAnimSymbol(pszName);
                SetFlexControllerGlobalIndex(pStudioHdr, i, nGlobal);
            }
        }
    }
}
