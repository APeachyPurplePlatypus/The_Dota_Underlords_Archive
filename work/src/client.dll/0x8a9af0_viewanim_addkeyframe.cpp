// src: str "viewanim_addkeyframe" (ConCommand callback); RTTI .?AVCViewAngleKeyFrame@@ (vtable client.dll:0xe9c168);
//      public Source SDK 2013 game/client/c_viewangleanimation.cpp.
//   viewanim_addkeyframe (0x8a9af0, 254 B).
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/w206_view_angle_animation.h"
#include <stdlib.h>

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

// client.dll:0x8a9af0 (254 B); src: str "viewanim_addkeyframe" (the console command it is registered for); guess: function name
void viewanim_addkeyframe(const CCommandContext& context, const CCommand& args)
{
    if (g_pTestAnimation) {
        QAngle vecAngles = g_vecViewAngles;

        float flTime = 0.2f;
        if (args.ArgC() > 1) {
            flTime = atof(args[1]);
        }

        int iFlags = 0;
        if (args.ArgC() > 1) {
            iFlags = atof(args[2]);
        }

        g_pTestAnimation->AddKeyFrame(new CViewAngleKeyFrame(vecAngles, flTime, iFlags));
    } else {
        Msg("No view anim created, use viewanim_create");
    }
}
