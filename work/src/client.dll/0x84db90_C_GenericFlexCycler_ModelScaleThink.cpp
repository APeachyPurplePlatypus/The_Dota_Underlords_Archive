// src: schema C_GenericFlexCycler, think registration client.dll:0x84ccda.
// src: guess - ModelScaleThink cycles the model scale between 0.25 and 1.75.
#include "source2/client_generic_flex_cycler.h"
#include <math.h>

enum { FLEX_CYCLER_TEST_THINK_CONTEXT = 0x266253ae };
void ClientSetNextThink(C_BaseEntity* pEntity, float flThinkTime, uint32_t nContextToken); // src: client.dll:0x25bd40

void C_GenericFlexCycler::ModelScaleThink() {
    float flPhase = fmodf(m_nTestIndex * (1.0f / 60.0f), 2.0f);
    if (flPhase >= 1.0f)
        flPhase = 2.0f - flPhase;

    SetModelScale(flPhase * 1.5f + 0.25f);
    ++m_nTestIndex;
    ClientSetNextThink(this, ReadClientCurTime() + g_pClientGlobalVars->m_flTickInterval, FLEX_CYCLER_TEST_THINK_CONTEXT);
}
