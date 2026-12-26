// src: RTTI (.?AVC_DevtestHierarchy2@@ in client.dll:0x5e62b0)
// Reconstructed C_DevtestHierarchy2 methods: OnPostDataChanged.

#include "../../include/source2/client_devtest_hierarchy2.h"

void C_DevtestHierarchy2::OnPostDataChanged(uint32_t nUpdateType) {
    BaseModelOnPostData();
    AddToEntityList(1, 0);
    if (nUpdateType > 1u) {
        void* pModel = GetModel();
        if (pModel) {
            m_bIsStaticProp = ((DevtestH2_GetModelFlags(pModel) >> 10) & 1u) == 0;
        }
        m_bInitModelEffects = true;
        AddToEntityList(1, 0);
        BaseAnimatingPostModel();
    }
}
