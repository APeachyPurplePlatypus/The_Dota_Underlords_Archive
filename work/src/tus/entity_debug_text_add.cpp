// src: RTTI (.?AVCEntityDebugGameSystem@@); server.dll:0x414d50..0x414e87 (311 B, 5 chunks),
//      client.dll:0x2d7fc0..0x2d80f7 (311 B, 5 chunks).
// CUtlVector<EntityDebugTextEntry_t>::InsertBefore(int, const EntityDebugTextEntry_t&) specialized
// for elem == 0 under MSVC /GL LTCG via AddToHead(entry) calls in EntityDebug_AddTextToEntity
// (server.dll:0x3ed3c0, client.dll:0x2ad4a0).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/debug_overlay_game_system.h"
#include "source2/entity_debug_game_system.h"

// guess: name. Caller of CUtlVector<EntityDebugTextEntry_t>::AddToHead (server.dll:0x3ed3c0, client.dll:0x2ad4a0).
void EntityDebug_AddTextToEntity(CEntityInstance* pEntity, const char* pszText, float flCurTime, float flDuration,
                                 const ColorRGBA_t& color) {
    if (!g_pEntityDebugGameSystem) {
        return;
    }
    EntityDebugTextEntry_t entry;
    entry.m_flStartTime = flCurTime;
    entry.m_flDuration = (flDuration < 0.0f) ? -9999.0f : flDuration;
    entry.m_sText.Set(pszText);
    entry.m_Color = color;

    CEntityHandle hEntity = GetEntityRefEHandle(pEntity);
    uint16_t idx = g_pEntityDebugGameSystem->m_EntityDebugText.Find(hEntity);
    if (idx != g_pEntityDebugGameSystem->m_EntityDebugText.InvalidIndex()) {
        g_pEntityDebugGameSystem->m_EntityDebugText[idx]->AddToHead(entry);
    } else {
        auto* pVec = new CUtlVector<EntityDebugTextEntry_t>();
        pVec->AddToHead(entry);
        g_pEntityDebugGameSystem->m_EntityDebugText.Insert(hEntity, pVec);
    }
}

// guess: name. Companion entry point calling AddToHead(entry) so LTCG keeps InsertBefore out-of-line while specializing elem == 0.
void EntityDebug_PrependEntry(CUtlVector<EntityDebugTextEntry_t>* pVec, const EntityDebugTextEntry_t& entry) {
    pVec->AddToHead(entry);
}
