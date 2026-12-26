// src: public Source SDK game/client/c_materialmodifycontrol.cpp C_MaterialModifyControl::OnDataChanged; vtable 0xe6d0f0 slot 86 (declared without virtual, like the other OnDataChanged overrides of the shared headers).
#include "../../include/source2/client_material_modify_control.h"
#include "../../include/source2/interfaces/imaterialsystem2.h"


// client.dll:0x7fb680 (239 B)
void C_MaterialModifyControl::OnDataChanged(int updateType) {
    if (updateType == DATA_UPDATE_CREATED) {
        m_hMaterial = g_pMaterialSystem2->FindOrCreateMaterialFromResource(m_szMaterialName);
        m_bHasNewAnimationCommands = true;
    }
    if (m_bNewAnimCommandsSemaphore != m_bOldAnimCommandsSemaphore)
        m_bHasNewAnimationCommands = true;
}
