// src: RTTI (.?AVCEnvMicrophone@@ in server.dll);
//      schema (work/schemas/server.dll.json: CEnvMicrophone 0x600 via work/include/source2/server_env_microphone.h);
//      str ("speaker DSP needs an audio mix input.  The convar is no longer used in source2\n" @ 0xf16f20);
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log).
// Reconstructed Source 2 server CEnvMicrophone::ActivateImpl (server.dll:0x830a80, 614 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/server_env_microphone.h"
#include "source2/server_entity_handle_list.h"

extern int LOG_SERVER; // src: server.dll:0x127ebec
extern CUtlVector<CHandle<CEnvMicrophone> > g_EnvMicrophones; // src: server.dll:0x127e278; guess: name

// server.dll:0x830a80 (614 B)
void CEnvMicrophone::ActivateImpl() {
    if (!m_bDisabled) {
        static int s_nDspWarnCount = 0; // src: server.dll:0x12b5e00
        if (s_nDspWarnCount < 1) {
            ++s_nDspWarnCount;
            if (LoggingSystem_IsChannelEnabled(LOG_SERVER, LS_ASSERT)) {
                LoggingSystem_Log(
                    LOG_SERVER,
                    LS_ASSERT,
                    "speaker DSP needs an audio mix input.  The convar is no longer used in source2\n");
            }
        }
    }

    if (m_iszSpeakerName.m_pString) {
        if (g_EnvMicrophones.Find(CHandle<CEnvMicrophone>(HandleFromEntity(this))) == -1) {
            g_EnvMicrophones.AddToTail(CHandle<CEnvMicrophone>(HandleFromEntity(this)));
        }
    }
}
