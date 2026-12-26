// src: RTTI - CBaseWorldPanel slot 16, client.dll:0x076800
#include "source2/client_worldpanel.h"

// src: guess - add a slot with default input state
void CBaseWorldPanel::AddInputState(int32_t slot)
{
    WorldPanelMapInsertKey(m_ButtonStates, slot);
}
