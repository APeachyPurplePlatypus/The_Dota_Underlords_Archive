#include "source2/server_func_areaportal_window.h"
#include "source2/tier1/utllinkedlist.h"

extern CUtlLinkedList<CFuncAreaPortalBase*> g_AreaPortals; // src: guess - server.dll:0x11f88c0
static constexpr uint32_t INVALID_PORTAL_NUMBER = UINT32_MAX;

// src: RTTI CFuncAreaPortalBase (server.dll vtable 0xf1a3a8), schema class ops 0x83f5c0
CFuncAreaPortalBase::CFuncAreaPortalBase()
{
    m_portalNumber = INVALID_PORTAL_NUMBER;
    m_AreaPortalsElement = g_AreaPortals.AddToTail(this);
    m_iPortalVersion = 0;
}
