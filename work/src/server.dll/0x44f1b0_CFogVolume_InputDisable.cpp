// src: str "CFogVolume" input table ("InputDisable"; server.dll:0x44ea50).
#include "source2/server_fog_volume.h"

// server.dll:0x44f1b0 (153 B)
void CFogVolume::InputDisable(inputdata_t&) {
    m_bDisabled = true;
    RemoveFromFogVolumes();
}
