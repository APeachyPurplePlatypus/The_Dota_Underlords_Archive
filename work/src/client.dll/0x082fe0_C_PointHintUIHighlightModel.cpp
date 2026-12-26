// src: RTTI (.?AVC_PointHintUIHighlightModel@@ in client.dll:0x082fe0)
// Reconstructed C_PointHintUIHighlightModel methods: OnPostDataChanged.

#include "../../include/source2/client_point_hint_highlight.h"

void C_PointHintUIHighlightModel::OnPostDataChanged(uint32_t nUpdateType) {
    BaseModelOnPostData();
    AddToEntityList(1, 0);
    if (nUpdateType > 1u) {
        void* pModel = GetModel();
        if (pModel) {
            m_bIsStaticProp = ((HintModel_GetModelFlags(pModel) >> 10) & 1u) == 0;
        }
        m_bInitModelEffects = true;
        AddToEntityList(1, 0);
        BaseAnimatingPostModel();
    }
    g_HintModelThinkList.SetNextClientThink(GetEntityHandle(), 0, &HintModel_ClientThinkThunk, -1293.0f);
}
