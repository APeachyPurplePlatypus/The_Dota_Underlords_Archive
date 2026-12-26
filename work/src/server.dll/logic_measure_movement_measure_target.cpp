// src: str logic_measure_movement measure target warning; public SDK SetMeasureTarget.
#include "source2/logic_measure_movement.h"

// SetMeasureTarget (server.dll:0x878460, 302 B)
void CLogicMeasureMovement::SetMeasureTarget(const char* pszName)
{
    SetHandle(m_hMeasureTarget, FindEntityByName(pszName, this));
    if (!EntityFromHandle(m_hMeasureTarget)) {
        if (_V_strnicmp_fast(m_strMeasureTarget ? m_strMeasureTarget : "", "!player", 8))
            Warning("logic_measure_movement: Unable to find measure target entity %s\n", pszName);
    }
}

