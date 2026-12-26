// src: RTTI (.?AVCGenericFlexCycler@@ in server.dll:0x83dde0, 177 B);
//      str (mode table at server.dll:0xf1ba00: "OSCILLATE_POSE_PARAMETERS", "TOGGLE_SEQUENCES", etc.);
//      schema (work/schemas/server.dll.json: CGenericFlexCycler::m_nTestMode +0x2880).
//      guess: method name DisplayModeThink.
#include "include/CGenericFlexCycler.h"
#include "source2/debug_overlay_game_system.h"

extern const char* const g_pszFlexCyclerTestModes[]; // server.dll:0xf1ba00
extern void DebugOverlay_EntityText(IDebugOverlay* pOverlay, CBaseEntity* pEntity, int nLineOffset,
                                    const char* pszText, double flDuration, int r, int g, int b, int a); // server.dll:0x711620

// server.dll:0x83dde0 (177 B)
void CGenericFlexCycler::DisplayModeThink() {
    DebugOverlay_EntityText(g_pCurrentDebugOverlay, this, 0, g_pszFlexCyclerTestModes[m_nTestMode],
                            1.0, 255, 255, 255, 255);
    Entity_SetNextThink(this, (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 1.0f, ThinkContextToken(0xdc94f83au));
}
