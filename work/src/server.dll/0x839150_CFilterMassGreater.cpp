// src: RTTI (.?AVCFilterMassGreater@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_filter_mass_greater.h);
//      reads server_filter_multiple.h read-only.
// Reconstructed Source 2 server CFilterMassGreater method (1 RVA / 218 B, exact-refs):
//   PassesFilterImpl (0x839150, 218 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_filter_mass_greater.h"

// server.dll:0x839150 (218 B)
bool CFilterMassGreater::PassesFilterImpl(CBaseEntity* pCaller, CBaseEntity* pEntity) {
    (void)pCaller;
    if (!FilterMassDetail::GetEntityPhysicsObject(pEntity)) {
        return false;
    }
    return FilterMassDetail::GetEntityPhysicsObject(pEntity)->GetMass() > m_fFilterMass;
}
