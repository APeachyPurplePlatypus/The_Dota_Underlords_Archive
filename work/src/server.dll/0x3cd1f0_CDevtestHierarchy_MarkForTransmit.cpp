// src: RTTI (.?AVCDevtestHierarchy@@ in server.dll, vtable slot 69);
//      CEntityInstance::GetEntityIndex (server.dll:0xb18d20), CBaseEntity::MarkForTransmit (server.dll:0x7d9630).
// Reconstructed Source 2 server CDevtestHierarchy::MarkForTransmit (server.dll:0x3cd1f0, 97 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_devtest.h"
#include "source2/server_rope_keyframe.h"

// server.dll:0x3cd1f0 (97 B)
void CDevtestHierarchy::MarkForTransmit(void* pInfo, bool bForce) {
    CEntityIndex idx = GetEntityIndex();
    const auto* info = static_cast<const CRopeCheckTransmitInfo*>(pInfo);
    if (!(info->m_pTransmitBits[static_cast<uint32_t>(idx.Get()) >> 5] & (1u << (idx.Get() & 31)))) {
        CBaseEntity::MarkForTransmit(pInfo, bForce);
    }
}
