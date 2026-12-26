// src: disasm server.dll:0x9e1550, 0x9e1590, 0x9e15d0 (3 x 64 B, Track B rebinds)
#include "source2/nav_edit_flags_g15.h"

void CC_NavEdit_ToggleFlagBit1() {
    int32_t nDepth = g_nNavEditCommandDepth + 1;
    if ((!NavMesh_IsDedicatedOrRestricted() || nDepth <= 0) && nDepth <= 1) {
        NavGenerationState_ToggleEditFlag(g_pTheNavMesh->m_pNavEditor, 0x02);
    }
}

void CC_NavEdit_ToggleFlagBit3() {
    int32_t nDepth = g_nNavEditCommandDepth + 1;
    if ((!NavMesh_IsDedicatedOrRestricted() || nDepth <= 0) && nDepth <= 1) {
        NavGenerationState_ToggleEditFlag(g_pTheNavMesh->m_pNavEditor, 0x08);
    }
}

void CC_NavEdit_ToggleFlagBit7() {
    int32_t nDepth = g_nNavEditCommandDepth + 1;
    if ((!NavMesh_IsDedicatedOrRestricted() || nDepth <= 0) && nDepth <= 1) {
        NavGenerationState_ToggleEditFlag(g_pTheNavMesh->m_pNavEditor, 0x80);
    }
}
