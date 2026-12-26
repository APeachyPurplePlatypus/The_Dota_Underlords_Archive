// src: RTTI .?AVCEnvBeam@@ slot 9; Source SDK game/server/EnvBeam.cpp CEnvBeam::Activate.
#include "source2/server_env_beam.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_filter_multiple.h"

void BaseEntityActivate(CBaseEntity* pSelf, int nActivateType); // src: server.dll:0x7d06f0
void Server_WearableUpdateCollisionBounds(CCollisionProperty* pProp); // src: server.dll:0x806810 (name of server_econ_wearable.h)

enum { SF_BEAM_TEMPORARY = 0x0008 }; // public Source SDK EnvBeam.cpp

// guess: name (public Source SDK CBaseEntity::HasSpawnFlags)
inline bool HasSpawnFlag(uint32_t nSpawnFlags, uint32_t nFlag) { return (nSpawnFlags & nFlag) != 0; }

// server.dll:0x82b280 (272 B)
void CEnvBeam::Activate(int nActivateType) {
    if (m_iFilterName.m_pString) {
        CBaseFilter* pFilter = dynamic_cast<CBaseFilter*>(FindEntityByName(nullptr, m_iFilterName, this));
        SetHandlePartsFromEntity(m_hFilter, pFilter);
    }
    BaseEntityActivate(this, nActivateType);
    Server_WearableUpdateCollisionBounds(&m_Collision);
    if (m_life == 0.0f && !HasSpawnFlag(m_spawnflags, SF_BEAM_TEMPORARY))
        BeamUpdateVars();
}
