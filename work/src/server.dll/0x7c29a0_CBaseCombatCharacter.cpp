// src: RTTI - CBaseCombatCharacter 0xeffbb0, CBasePlayer 0xf5fe98,
// CBaseMultiplayerPlayer 0xf0d8d8 and CDACPlayer 0xdf6588 all use slot 385.
// src: guess - clear the cached nav area if it appears in the sorted removal list.
// Slot 382 (0x7c2930) checks the same area/mesh pair against g_pTheNavMesh.
#include "source2/server_entities.h"
#include <algorithm>

void CBaseCombatCharacter::OnNavAreasRemoved(int count, CNavArea** areas)
{
    if (std::binary_search(areas, areas + count, m_lastKnownArea))
        ClearLastKnownArea();
}
