// src: public Source SDK game/server/voice_gamemgr.cpp VoiceServerDebug; ConVar "voice_serverdebug" (server.dll:0x128dc10,
//      registered by the dynamic initialiser server.dll:0x087c30); caller server.dll:0x98c5f0 (str "vban", "VModEnable").
// server.dll:0x98c550 (99 B). Area game.
#include <stdarg.h>
#include "source2/tier1/convar.h"

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params);
extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

extern ConVar voice_serverdebug; // src: str "voice_serverdebug" (server.dll:0x128dc10)

void VoiceServerDebug(const char* pFmt, ...)
{
    char msg[4096];
    va_list marker;

    if (!voice_serverdebug.GetInt())
        return;

    va_start(marker, pFmt);
    V_vsnprintf(msg, sizeof(msg), pFmt, marker);
    va_end(marker);

    Msg("%s", msg);
}
