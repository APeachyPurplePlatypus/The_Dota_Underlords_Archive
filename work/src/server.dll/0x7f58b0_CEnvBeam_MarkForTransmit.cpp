// src: RTTI (.?AVCEnvBeam@@ in server.dll, vtable slot 69);
//      CEntityInstance::GetEntityIndex (server.dll:0xb18d20), CBaseEntity::MarkForTransmit (server.dll:0x7d9630).
// Reconstructed Source 2 server CEnvBeam::MarkForTransmit (server.dll:0x7f58b0, 218 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_env_beam.h"
#include "source2/server_rope_keyframe.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/tier1_containers.h"

// server.dll:0x7f58b0 (218 B)
void CEnvBeam::MarkForTransmit(void* pInfo, bool bForce) {
    // Are we already marked for transmission?
    CEntityIndex idx = GetEntityIndex();
    const auto* info = static_cast<const CRopeCheckTransmitInfo*>(pInfo);
    if (info->m_pTransmitBits[static_cast<uint32_t>(idx.Get()) >> 5] & (1u << (idx.Get() & 31)))
        return;

    // body of the base class function (server.dll:0x7d9630)
    CBaseEntity::MarkForTransmit(pInfo, bForce);

    for (int i = 0; i < 10; i++) {
        CBaseEntity* pEntity = EntityInstanceFromHandle(g_pEntityList, m_hAttachEntity[i]);
        if (pEntity)
            pEntity->MarkForTransmit(pInfo, bForce);
    }
}
