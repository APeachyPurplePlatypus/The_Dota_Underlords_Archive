// src: RTTI .?AVCViewEffects@@ (client.dll vtable 0xe9c868, slot 17); public Source SDK 2013 game/client/view_effects.cpp (Shake).
// Build scope: /GL link of this source alone. Compiled without /GL the pointer g_pClientGlobalVars is loaded after the field stores,
// shipped loads it before them. The writer of the pointer (SetGlobals) makes no difference here.
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE // the sized operator delete is a function of the module and is called here: client.dll:0x8a859d -> 0xacbeb0
#include "source2/client_vieweffects.h"

#define MAX_SHAKES 32 // UNDONE: Allow limit on shakes?

// client.dll:0x8a8410 (475 B)
void CViewEffects::Tilt(const ScreenTilt_t& data)
{
    if ((data.command == SHAKE_START || data.command == SHAKE_START_RUMBLEONLY) && m_ShakeList.Count() < MAX_SHAKES) {
        screentilt_t* pNewTilt = new screentilt_t;

        pNewTilt->easeInOut = data.easeInOut;
        pNewTilt->angle = data.angle;
        pNewTilt->duration = data.duration;
        pNewTilt->tiltTime = data.time;
        pNewTilt->starttime = ReadClientCurTime();
        pNewTilt->endtime = pNewTilt->starttime + data.duration;
        pNewTilt->command = data.command;

        m_TiltList.AddToTail(pNewTilt);
    } else if (data.command == SHAKE_STOP) {
        ClearAllTilts();
    }
}
