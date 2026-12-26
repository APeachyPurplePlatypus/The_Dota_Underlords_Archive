// src: RTTI & datamap (CEnvScreenOverlay::InputStopOverlay in server.dll);
//      str ("env_screenoverlay %s has no overlays to display.\n");
//      imp (tier0.dll!Warning).
// Reconstructed Source 2 server CEnvScreenOverlay::InputStopOverlay (1 function, 175 B, exact-refs).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include /fp:fast`).

#include "include/w31_entity_overlay_fpfast.h"

static inline const char* OverlaySymbolString(CUtlSymbolLarge str) {
    return str.m_pString ? str.m_pString : "";
}

static inline CUtlSymbolLarge OverlayEntityName(const CEntityIdentity* pIdentity) {
    CUtlSymbolLarge name;
    name.m_pString = pIdentity->m_name;
    return name;
}

// server.dll:0x828680 (175 B, exact-refs)
void CEnvScreenOverlayStopOps::InputStopOverlay() {
    if (!m_iszOverlayNames[0].m_pString) {
        Warning("env_screenoverlay %s has no overlays to display.\n", OverlaySymbolString(OverlayEntityName(m_pEntity)));
        return;
    }
    m_flStartTime = -1.0f;
    m_bIsActive = false;
}
