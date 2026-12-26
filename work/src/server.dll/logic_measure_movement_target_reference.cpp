// src: str - logic_measure_movement movement reference warning; server.dll:0x8787b0.
#include "source2/logic_measure_movement.h"

void CLogicMeasureMovement::SetTargetReference(const char* pszName)
{
    SetHandle(m_hTargetReference, FindEntityByName(pszName, this));
    if (!EntityFromHandle(m_hTargetReference))
        Warning("logic_measure_movement: Unable to find movement reference entity %s\n", pszName);
}
