// src: class C_GenericFlexCycler (schema work/schemas/client.dll.json);
//      str "OSCILLATE_POSE_PARAMETERS" @ 0xe88db8, "USE_PROCEDURAL_BONES" @ 0xe88ec0; client.dll:0x84d0c0 (181 B)
// guess: C_GenericFlexCycler_DisplayTestModeThink (draws current test mode name as entity text overlay every second)

#include "source2/client_generic_flex_cycler.h"

enum { FLEX_CYCLER_DISPLAY_THINK_CONTEXT = 0xdc94f83a };

class IDebugOverlay;
extern IDebugOverlay* ClientGetWorldDebugOverlay(void* pContext, uint32_t nWorldGroupId); // src: client.dll:0x6d9ba0
extern void ClientAddEntityTextOverlay(IDebugOverlay* pOverlay, C_BaseEntity* pEntity, int nLineOffset,
                                       const char* pszText, double flDuration,
                                       int r, int g, int b, int a); // src: client.dll:0x6da060
extern void ClientSetNextThink(C_BaseEntity* pEntity, float flThinkTime, uint32_t nContextToken); // src: client.dll:0x25bd40

static const char* const s_pszTestModeNames[] = {
    "",
    "OSCILLATE_POSE_PARAMETERS",
    "ADD_AND_REMOVE_ANIMATION_LAYERS",
    "TRIGGER_ANIM_EVENTS",
    "TOGGLE_SEQUENCES",
    "TEST_MODEL_SCALE",
    "CLIENT_SIDE_RAGDOLL",
    "USE_PROCEDURAL_BONES",
    "RESET_SEQUENCES",
};

// client.dll:0x84d0c0 (181 B)
void C_GenericFlexCycler_DisplayTestModeThink(C_GenericFlexCycler* pSelf) {
    IDebugOverlay* pOverlay = ClientGetWorldDebugOverlay(pSelf, pSelf->m_worldGroupId);
    ClientAddEntityTextOverlay(pOverlay, pSelf, 0, s_pszTestModeNames[pSelf->m_nTestMode], 1.0, 255, 255, 255, 255);
    ClientSetNextThink(pSelf, ReadClientCurTime() + 1.0f, FLEX_CYCLER_DISPLAY_THINK_CONTEXT);
}
