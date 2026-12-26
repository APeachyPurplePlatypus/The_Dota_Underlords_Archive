// src: RTTI (.?AVC_Team@@ in client.dll:0x8107e0)
// Reconstructed C_Team methods: UpdateOnRemove.

#include "../../include/source2/client_team.h"

#include <string.h>

void C_Team::UpdateOnRemove() {
    int32_t nFound = -1;
    for (int32_t i = 0; i < g_Teams.m_Size; ++i) {
        if (g_Teams.m_pElems[i] == this) {
            nFound = i;
            break;
        }
    }
    if (nFound != -1) {
        int32_t nShift = g_Teams.m_Size - nFound - 1;
        if (nShift > 0) {
            memmove(&g_Teams.m_pElems[nFound], &g_Teams.m_pElems[nFound + 1], static_cast<size_t>(nShift) * sizeof(C_Team*));
        }
        --g_Teams.m_Size;
    }
    Team_BaseEntityUpdateOnRemove(this);
}
