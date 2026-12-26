// src: RTTI (.?AVC_Beam@@ in client.dll:0x7bd330, 0x7bd5d0)
// Reconstructed C_Beam::OnDataChanged and Precache.

#include "../../include/source2/client_beam.h"

void C_Beam::OnDataChanged(int32_t updateType) {
    (void)updateType;
    BaseModelOnPostData();
    BaseEntity_SetNextClientThink(this, 1, 0);
}

void C_Beam::Precache(CHintPrecacheContext* pCtx) {
    HintEntityInstance_Precache(this, pCtx);
    IHintResourcePrecacher* pPrecacher = pCtx->m_pPrecacher;
    if (!pPrecacher) {
        pPrecacher = g_pHintEntitySystem->m_pDefaultPrecacher;
    }
    if (!pPrecacher->IsComplete()) {
        if (V_GetFileExtension("particles/beams/default_beam.vpcf") ||
            V_GetFileExtension("particles/beams/default_beam.vpcf")) {
            pPrecacher->Precache("particles/beams/default_beam.vpcf");
        } else {
            Warning("Attempted to find unknown particle system \"%s\"\n", "particles/beams/default_beam.vpcf");
        }
    }
}
