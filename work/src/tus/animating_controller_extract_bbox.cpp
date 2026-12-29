// server.dll:0x6fe0e0 / client.dll:0x5f8e90 (365 B x2 = 730 B): CBaseAnimatingController::ExtractBbox / C_BaseAnimatingController::ExtractBbox
// src: public Source SDK CBaseAnimating::ExtractBbox; client_entities.h slot 25 (+0xc8); server.dll:0x805b17
#include <float.h>

#ifdef CLIENT_DLL
#include "source2/client_base_animating_controller.h"
typedef C_BaseAnimatingController AnimatingController_t;
#else
#include "source2/server_animating_controller.h"
typedef CBaseAnimatingController AnimatingController_t;
#endif

#include "source2/client_anim_graph_save_restore_ops.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/studio_hdr.h"

static inline float BoundsMin(float a, float b) { return (a < b) ? a : b; }
static inline float BoundsMax(float a, float b) { return (a > b) ? a : b; }

static inline Vector VectorMinVal(const Vector& a, const Vector& b) {
    return Vector(BoundsMin(a.x, b.x), BoundsMin(a.y, b.y), BoundsMin(a.z, b.z));
}

static inline Vector VectorMaxVal(const Vector& a, const Vector& b) {
    return Vector(BoundsMax(a.x, b.x), BoundsMax(a.y, b.y), BoundsMax(a.z, b.z));
}

// Lightweight strong resource handle view matching CModelState::m_hModel (CStrongHandle<InfoForResourceTypeCModel>).
struct CModelStrongHandleView {
    CStudioHdr** m_pData;
    bool IsValid() const { return m_pData != nullptr && *m_pData != nullptr; }
    CStudioHdr* Get() const { return m_pData ? *m_pData : nullptr; }
};

void AnimatingController_t::ExtractBbox(Vector& mins, Vector& maxs) {
    mins.Init();
    maxs.Init();

    CSkeletonInstance* pSkeleton = m_pSkeletonInstance;
    CModelStrongHandleView hModel = { reinterpret_cast<CStudioHdr**>(pSkeleton->m_modelState.m_hModel) };
    if (!hModel.IsValid())
        return;
    CStudioHdr* pStudioHdr = hModel.Get();

    CAnimGraphSaveableInstance* pAnimGraph = GetAnimGraphInstance();
    if (pAnimGraph) {
        const CUtlVector<CAnimGraphActiveSequence>& activeSequences = pAnimGraph->GetActiveSequences();
        int nCount = activeSequences.Count();
        if (nCount != 0) {
            mins.Init(FLT_MAX, FLT_MAX, FLT_MAX);
            maxs.Init(-FLT_MAX, -FLT_MAX, -FLT_MAX);
            if (nCount > 0) {
                uint32_t n = static_cast<uint32_t>(nCount);
                for (uint32_t i = 0; i < n; ++i) {
                    Vector seqMins, seqMaxs;
                    pStudioHdr->GetSequenceBounds(activeSequences.Base()[i].m_hSequence, seqMins, seqMaxs);
                    mins = VectorMinVal(mins, seqMins);
                    maxs = VectorMaxVal(maxs, seqMaxs);
                }
            }
        }
    } else {
        pStudioHdr->GetSequenceBounds(GetBaseLayerSequence(), mins, maxs);
    }

    ExpandBoundsForParentSkeleton(pSkeleton, mins, maxs);
}
