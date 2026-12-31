#include "source2/server_fog_volume.h"
#include "source2/tier1/utlvector.h"

// server.dll:0x44f080 (282 B)
// src: CFogVolume::AddToFogVolumes; inlined CUtlVector<CFogVolume*>::AddToTail + CUtlMemory::Grow
void CFogVolume::AddToFogVolumes() {
    if (m_bInFogVolumesList)
        return;
    int nElement = s_FogVolumes.AddToTail();
    s_FogVolumes[nElement] = this;
    m_bInFogVolumesList = true;
}
