// src: RTTI (.?AVC_BaseAttributableItem@@ in client.dll:0x8e0df0)
// Reconstructed C_BaseAttributableItem::OnDataChanged.

#include "../../include/source2/client_base_attributable_item.h"

void C_BaseAttributableItem::OnDataChanged(int32_t updateType) {
    if (updateType == 0) {
        m_bParticleSystemsCreated = false;
        m_bAttachmentDirty = true;
    }
    BaseAnimatingOnDataChanged(updateType);
    GetAttributeContainer()->OnDataChanged(updateType);
}
