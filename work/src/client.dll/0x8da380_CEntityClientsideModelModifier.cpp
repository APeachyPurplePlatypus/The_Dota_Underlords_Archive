// src: RTTI (.?AVCEntityClientsideModelModifier@@ in client.dll:0x8da380)
// Reconstructed CEntityClientsideModelModifier::InitFromKV.

#include "../../include/source2/client_entity_clientside_model_modifier.h"

void CEntityClientsideModelModifier::InitFromKV() {
    m_bReplaceAnimations = (m_pKV->GetInt("replace_animations", 0) != 0);
    m_sActivity.Set(m_pKV->GetString("portrait_activity", "", 0, nullptr));
}
