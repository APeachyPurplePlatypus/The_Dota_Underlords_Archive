#include "source2/dac_game_constants.h"
#include "source2/tier0/dbg.h"

// src: str assertion site in dac_gameconstants.cpp, line 55
const CDACGameConstants* DACGameConstants() {
    if (!g_pDACGameConstants) {
        static AssertSiteState_t state;
        static const AssertSiteInfo_t site = {
            &state, nullptr, R"(C:\buildworker\dac_rel_win64\build\src\game\shared\dac\dac_gameconstants.cpp)",
            __FUNCTION__, "s_DACGameConstantsSystem.m_pConstants", "55", 0x14
        };
        if (AssertMsg_ConditionFailed(&site, "DACGameConstants is being called before the actual game constants "
                                             "have been initialized. This is a code bug."))
            __debugbreak();
    }

    if (g_pDACGameConstants)
        return g_pDACGameConstants;

    static CDACGameConstants defaults = CDACGameConstants();
    return &defaults;
}
