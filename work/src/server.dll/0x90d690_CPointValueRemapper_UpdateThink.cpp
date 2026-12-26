// CPointValueRemapper::UpdateThink
// src: data description of CPointValueRemapper (server.dll:0x90b540, "UpdateThink")
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_point_value_remapper.h"
#include "source2/server_curtime.h"

// server.dll:0x90d690 (212 B); 0 of 6 references proven, the others masked
void CPointValueRemapper::UpdateThink() {
    float flDeltaTime = CurTime() - m_flPreviousUpdateTickTime;
    m_flPreviousUpdateTickTime = CurTime();

    if (UpdateInput(flDeltaTime)) {
        Engage();
    } else {
        Disengage();
        UpdateMomentum(flDeltaTime);
    }
}
