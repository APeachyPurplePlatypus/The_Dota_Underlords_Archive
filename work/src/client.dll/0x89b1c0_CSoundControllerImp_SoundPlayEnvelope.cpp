// src: RTTI .?AVCSoundControllerImp@@ (client.dll vtable slot 19 -> 0x89b1c0, twin server.dll:0x959810); str "Trying to play envelope on invalid sound event %s\n";
//      public Source SDK 2013 game/shared/soundenvelope.cpp CSoundControllerImp::SoundPlayEnvelope.
#include "../../include/source2/server_sound_patch.h"
#include "../../include/source2/vstdlib_random.h"

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);
extern "C" __declspec(dllimport) void Msg(const char* pMsgFormat, ...);

extern int g_nSoundControllerLogChannel; // src: guess - client.dll:0x114cab8

// The client's uniform random stream is an object here, called through its vtable. // guess: names
class CUniformRandomStream;
extern CUniformRandomStream g_ClientRandomStream; // src: client.dll:0x1169b00
inline IUniformRandomStream* RandomStream() { return reinterpret_cast<IUniformRandomStream*>(&g_ClientRandomStream); }

// client.dll:0x89b1c0 (438 B)
// The body is the same in both modules; only the random stream differs (client: an object, server: the `random` pointer).
float CSoundControllerImp::SoundPlayEnvelope(CSoundPatch* pSound, soundcommands_t soundCommand, envelopePoint_t* points, int numPoints) {
    if (pSound->m_guid == 0) {
        if (LoggingSystem_IsChannelEnabled(g_nSoundControllerLogChannel, LS_WARNING)) {
            LoggingSystem_Log(g_nSoundControllerLogChannel, LS_WARNING,
                              "Trying to play envelope on invalid sound event %s\n",
                              pSound->m_iszSoundScriptName ? pSound->m_iszSoundScriptName : "");
        }
        return 1.0f;
    }

    float amplitude = 0.0f;
    float duration = 0.0f;
    float totalEnvelopeTime = 0.0f;

    // Clear out all previously acting envelopes
    CommandClear(pSound);

    // Evaluate and play all points
    for (int i = 0; i < numPoints; i++) {
        // -1 for both ends keeps the previous amplitude
        if (points[i].amplitudeMin != -1 || points[i].amplitudeMax != -1) {
            amplitude = RandomStream()->RandomFloat(points[i].amplitudeMin, points[i].amplitudeMax);
        } else if (i == 0) {
            Msg("Invalid starting amplitude value in envelope!  (Cannot be -1)\n");
        }

        // -1 for both ends keeps the previous duration
        if (points[i].durationMin != -1 || points[i].durationMax != -1) {
            duration = RandomStream()->RandomFloat(points[i].durationMin, points[i].durationMax);
        } else if (i == 0) {
            Msg("Invalid starting duration value in envelope! (Cannot be -1)\n");
        }

        CommandAdd(pSound, totalEnvelopeTime, soundCommand, duration, amplitude);
        totalEnvelopeTime += duration;
    }

    return totalEnvelopeTime;
}
