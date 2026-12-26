// src: RTTI (.?AVC_PhysPropClientside@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_props.h
// Reconstructed Source 2 C_PhysPropClientside::TakeDamage (client.dll:0x876400, 95 B chained).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_props.h"

// client.dll:0x876400 (95 B)
void C_PhysPropClientside::TakeDamage(int nDamage) {
    if (m_takedamage) {
        SetHealth(GetHealth() - nDamage);
        if (GetHealth() <= 0) {
            Break();
        }
    }
}
