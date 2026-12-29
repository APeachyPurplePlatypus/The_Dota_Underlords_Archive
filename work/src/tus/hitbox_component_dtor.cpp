// Canonical CHitboxComponent::~CHitboxComponent().
// src: RTTI (.?AVCHitboxComponent@@ : CEntityComponent); server.dll:0x0a6980..0x0a6aa2 (290 B, 7 chunks),
//      client.dll:0x24ccd0..0x24cdf2 (290 B, 7 chunks).
#include "source2/client_entities.h"

// guess: name. Global table of active hitbox component slots (server.dll:0x126f228, client.dll:0x114d538)
// and its free-index vector (server.dll:0x126f240, client.dll:0x114d550).
struct HitboxComponentTable_t {
    CUtlVector<uint32_t> m_vecSlots;
    CUtlVector<int32_t> m_vecFreeSlots;
};

extern HitboxComponentTable_t g_HitboxComponentTable;

CHitboxComponent::~CHitboxComponent() {
    int32_t nIndex = m_nTableIndex;
    if (nIndex != -1) {
        g_HitboxComponentTable.m_vecSlots[nIndex] = 0;
        g_HitboxComponentTable.m_vecFreeSlots.AddToTail(nIndex);
    }
}
