// src: schema (work/schemas/server.dll.json: CBaseAnimating 0x7a0, CDynamicProp 0xaf8,
//      CDevtestHierarchy 0xb60, CDevtestHierarchy2 0x7a0);
//      RTTI (.?AVCDevtestHierarchy@@, .?AVCDevtestHierarchy2@@, .?AVCDynamicProp@@) in server.dll

#include "../../include/source2/server_devtest.h"

// server.dll:0x6f30b0 (52 B)
void CDevtestHierarchy2::UpdateOnRemove() {
    if (m_bHasAnimGraphCache) {
        m_bHasAnimGraphCache = false;
    }
    Devtest_GlowReset(m_Glow, 0);
    Devtest_BaseUpdateOnRemove(this);
}
