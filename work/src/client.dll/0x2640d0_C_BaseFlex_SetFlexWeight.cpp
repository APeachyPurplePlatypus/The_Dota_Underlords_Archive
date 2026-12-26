// src: guess - C_BaseFlex::SetFlexWeight, client.dll:0x2640d0. Schema m_flexWeight +0x8b8,
// RTTI CNetworkUtlVectorBase<float> in 0x041060, count and vector resize in 0x7d3740.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/convar.h"
#include <string.h>

// src: guess - SDK flex controller name and type, limits read by client.dll:0x2640d0.
struct mstudioflexcontroller_t {
    const char* type;
    const char* name;
    float min;
    float max;
};
static_assert(offsetof(mstudioflexcontroller_t, min) == 0x10, "flex range");

extern int32_t GetModelFlexControllerCount(void* pModel, int32_t nArg); // src: client.dll:0xaec3d0
extern const mstudioflexcontroller_t* GetFlexController(const CStudioHdr* pModel, int index); // src: guess - client.dll:0xaed1f0 indexes the pointer table at +0x308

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
        value = (flWeight - pController->min) / (pController->max - pController->min);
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
