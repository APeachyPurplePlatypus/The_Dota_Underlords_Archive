// src: RTTI (.?AVC_PhysPropClientside@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_props.h
// Reconstructed Source 2 C_PhysPropClientside methods (2 RVAs in client.dll):
//   UpdateOnRemove (0x875400, 30 B), Touch (0x875420, 195 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_props.h"

struct CPhysPropHelpers {
    static void UnregisterClientProp(C_PhysPropClientside* pProp, C_PhysPropClientside* pSame); // src: client.dll:0x2bc160
};

// client.dll:0x875400 (30 B)
void C_PhysPropClientside::UpdateOnRemove() {
    CPhysPropHelpers::UnregisterClientProp(this, this);
    BaseUpdateOnRemove();
}

// client.dll:0x875420 (195 B)
void C_PhysPropClientside::Touch(C_BaseEntity* pOther) {
    if (ReadClientCurTime() > m_flTouchDelta) {
        OnTouchSound(pOther);
        m_flTouchDelta = ReadClientCurTime() + 0.1f;
    }
    BaseTouch(pOther);
}
