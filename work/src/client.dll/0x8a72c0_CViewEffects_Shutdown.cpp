// src: RTTI (.?AVCViewEffects@@ client.dll vtable 0xe9c868, slot 1 / +0x08; imp:tier0.dll!g_pMemAlloc)
// Reconstructed Source 2 client CViewEffects::Shutdown (client.dll:0x8a72c0, 189 B, 5 chunks).
// Compiler: MSVC 14.29.30148 (`--profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include "source2/client_vieweffects.h"

// client.dll:0x8a72c0 (189 B, 5 chunks)
void CViewEffects::Shutdown() {
    m_MessageHooks.Shutdown();
}
