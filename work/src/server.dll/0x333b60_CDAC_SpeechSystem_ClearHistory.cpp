// src: RTTI (.?AVCDAC_SpeechSystem@@, server.dll:0x333b60 / client.dll:0x6cd6a0);
//      callees 0xbd3d10 (CRR_Response::~CRR_Response);
//      layout in work/include/source2/server_dac_speech.h.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include "source2/server_dac_speech.h"

// server.dll:0x333b60 (203 B) / client.dll:0x6cd6a0 (203 B)
// src: guess - clears all recorded speech history vectors across all 17 concept maps
void CDAC_SpeechSystem::ClearHistory()
{
    for (int i = 0; i < k_EDACResponseConcept_Count; ++i) {
        auto& mapHistory = m_Speech.m_mapHistory[i];
        for (int j = 0; j < mapHistory.MaxElement(); ++j) {
            if (mapHistory.IsValidIndex(j)) {
                auto& bucket = mapHistory[j];
                bucket.m_vecPlayed.RemoveAll();
                bucket.m_flLastSpokenTime = 0.0f;
            }
        }
    }
}
