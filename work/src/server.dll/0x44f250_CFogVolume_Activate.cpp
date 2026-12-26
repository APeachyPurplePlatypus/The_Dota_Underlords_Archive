// src: RTTI .?AVCFogVolume@@ slot 9; the casts name CFogController, CPostProcessController and CColorCorrection.
#include "source2/server_fog_volume.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_color_correction.h"
#include "source2/server_entity_name_search.h"

void BaseEntityActivate(CBaseEntity* pSelf, int nActivateType); // src: server.dll:0x7d06f0
void Server_WearableUpdateCollisionBounds(CCollisionProperty* pProp); // src: server.dll:0x806810 (name of server_econ_wearable.h)

class CFogController : public CBaseEntity {};
class CPostProcessController : public CBaseEntity {};

// server.dll:0x44f250 (560 B)
void CFogVolume::Activate(int nActivateType) {
    BaseEntityActivate(this, nActivateType);
    Server_WearableUpdateCollisionBounds(&m_Collision);
    SetHandlePartsFromEntity(m_hFogController, dynamic_cast<CFogController*>(FindEntityByName(nullptr, m_fogName, this)));
    SetHandlePartsFromEntity(m_hPostProcessController, dynamic_cast<CPostProcessController*>(FindEntityByName(nullptr, m_postProcessName, this)));
    SetHandlePartsFromEntity(m_hColorCorrection, dynamic_cast<CColorCorrection*>(FindEntityByName(nullptr, m_colorCorrectionName, this)));
    if (!m_bDisabled)
        AddToFogVolumes();
}
