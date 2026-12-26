// src: RTTI .?AVCViewEffects@@ (client.dll vtable 0xe9c868); public Source SDK 2013 game/client/view_effects.cpp.
//   the "Shake" and "Fade" user messages (0x8a6d90, 285 B; 0x8a6eb0, 273 B), shake_stop (0x8a7420, 223 B), shake_testpunch (0x8a7500, 403 B).
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_vieweffects.h"
#include "../../include/source2/client_command_args.h"
#include "usermessages.pb.h"
#include <stdlib.h>

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

// client.dll:0x8a6d90 (285 B)
void __MsgFunc_Shake(const CUserMessageShake& msg)
{
    ScreenShake_t shake;

    shake.command = msg.command();
    shake.amplitude = msg.amplitude();
    shake.frequency = msg.frequency();
    shake.duration = msg.duration();
    shake.direction.Init();

    GetViewEffects()->Shake(shake);
}

// client.dll:0x8a6eb0 (273 B)
void __MsgFunc_Fade(const CUserMessageFade& msg)
{
    ScreenFade_t fade;

    fade.duration = msg.duration();
    fade.holdTime = msg.hold_time();
    fade.fadeFlags = msg.flags();
    fade.color.SetRawColor(msg.color());

    GetViewEffects()->Fade(fade);
}

// client.dll:0x8a7420 (223 B)
void CC_Shake_Stop()
{
    GetViewEffects()->ClearAllShakes();
}

// client.dll:0x8a7500 (403 B)
void CC_Shake_TestPunch(const CCommandContext& context, const CCommand& args)
{
    if (args.ArgC() < 7) {
        Msg("Usage: %s x y z f a d\nwhere x,y,z are direction of screen punch\n      f     is  frequency (1 means three bounces before settling)\n      a     is  amplitude\n      d     is  duration\n", args[0]);
    }

    float x = atof(args[1]);
    float y = atof(args[2]);
    float z = atof(args[3]);
    float f = atof(args[4]);
    float a = atof(args[5]);
    float d = atof(args[6]);

    GetViewEffects()->ClearAllShakes();
}
