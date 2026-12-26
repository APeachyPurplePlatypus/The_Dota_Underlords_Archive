// src: str "fadeout", "fadein" (command registrations server.dll:0x6bea0, 0x6bef0); public Source SDK game/server/util.cpp
//      CC_FadeOut / CC_FadeIn, UTIL_ScreenFade, UTIL_ScreenFadeBuild, FixedUnsigned16
#include <stdlib.h>

#include "source2/client_command_args.h"
#include "source2/server_entity_index_lookup.h"
#include "include/screen_fade.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pszText);

// guess: name. The optional r g b (a) arguments after the time
inline void ReadFadeColor(const CCommand& args, Color& clr) {
    if (args.ArgC() > 4) {
        clr.r = static_cast<uint8_t>(V_atoi(args[2]));
        clr.g = static_cast<uint8_t>(V_atoi(args[3]));
        clr.b = static_cast<uint8_t>(V_atoi(args[4]));
        if (args.ArgC() > 5)
            clr.a = static_cast<uint8_t>(V_atoi(args[5]));
    }
}

// server.dll:0x82e0c0
void CC_FadeOut(const CCommandContext& context, const CCommand& args) {
    float flFade = 2.0f;
    if (args.ArgC() > 1)
        flFade = static_cast<float>(atof(args[1]));
    Color clr(0, 0, 0, 255);
    ReadFadeColor(args, clr);
    UTIL_ScreenFade(UTIL_GetCommandClient(), clr, flFade, 0, FFADE_OUT | FFADE_PURGE | FFADE_STAYOUT);
}

// server.dll:0x82e240
void CC_FadeIn(const CCommandContext& context, const CCommand& args) {
    float flFade = 2.0f;
    if (args.ArgC() > 1)
        flFade = static_cast<float>(atof(args[1]));
    Color clr(0, 0, 0, 255);
    ReadFadeColor(args, clr);
    UTIL_ScreenFade(UTIL_GetCommandClient(), clr, flFade, 0, FFADE_IN | FFADE_PURGE);
}
