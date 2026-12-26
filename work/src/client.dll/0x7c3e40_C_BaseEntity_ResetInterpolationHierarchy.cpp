// src: C_BaseEntity; the function next to C_BaseEntity::SetPredictable's helpers (client.dll:0x7c3ab0, 0x7c3df0)
#include "../../include/source2/client_entities.h"

void OnPredictableChanged(C_BaseEntity* pEntity);             // src: client.dll:0x7c3ab0
void LatchInterpolationGroup(C_BaseEntity* pEntity, int nGroup); // src: client.dll:0x7c9a20 guess: name

// guess: name; the same statements stand out of line at client.dll:0x7c30e0 (a change callback of C_BaseEntity).
static inline void MarkInterpolationGroupsChanged(C_BaseEntity* pEntity) {
    for (int i = 0; i < 3; i++)
        pEntity->m_NetworkTransmitComponent[0x17a + i * 0x40] = 1;
}

// guess: name. Marks the three interpolation groups of the entity and of everything attached to it for a new start.
// client.dll:0x7c3e40 (140 B)
void ResetInterpolationHierarchy(C_BaseEntity* pEntity) {
    MarkInterpolationGroupsChanged(pEntity);
    OnPredictableChanged(pEntity);
    for (int i = 0; i < 3; i++)
        LatchInterpolationGroup(pEntity, i);
    for (C_BaseEntity* pChild = pEntity->FirstMoveChild(); pChild; pChild = pChild->NextMovePeer())
        ResetInterpolationHierarchy(pChild);
}
