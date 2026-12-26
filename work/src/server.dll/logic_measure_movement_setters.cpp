// src: str - logic_measure_movement measure reference and movement target warnings.
#include "source2/logic_measure_movement.h"

// SetMeasureReference (server.dll:0x878590, 258 B)
void CLogicMeasureMovement::SetMeasureReference(const char* pszName)
{
    SetHandle(m_hMeasureReference, FindEntityByName(pszName, this));
    if (!EntityFromHandle(m_hMeasureReference))
        Warning("logic_measure_movement: Unable to find measure reference entity %s\n", pszName);
}

// SetTarget (server.dll:0x8786a0, 258 B)
void CLogicMeasureMovement::SetTarget(const char* pszName)
{
    SetHandle(m_hTarget, FindEntityByName(pszName, this));
    if (!EntityFromHandle(m_hTarget))
        Warning("logic_measure_movement: Unable to find movement target entity %s\n", pszName);
}

