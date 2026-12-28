// src: public Source SDK 2013 game/server/cbase.cpp CEventQueue::AddEvent (client.dll:0xa4c080, server.dll:0xb1dcc0, 224 B x2)

#define SOURCE2_UTLSYMBOLLARGE_USER_COPY
#include <string.h>

#include "source2/entity_event_queue.h"

void CEntitySystemEventQueue::AddEvent(CEntityInstance* pTarget, const char* pszTargetInput, CEntityInstance* pActivator,
                                       CEntityInstance* pCaller, const CVariant& value, float flDelay, int nOutputID) {
    CEntityHandle hTarget = HandleFromEntity(pTarget);
    CUtlSymbolLarge iszTargetInput;
    if (pszTargetInput && pszTargetInput[0] == '\0') {
        iszTargetInput = CUtlSymbolLarge();
    } else {
        CUtlSymbolLarge sym = m_SymbolTable.AddString(pszTargetInput, pszTargetInput ? static_cast<int>(strlen(pszTargetInput)) : 0);
        iszTargetInput = sym;
    }
    AddEvent(hTarget, iszTargetInput, pActivator, pCaller, value, flDelay, nOutputID);
}
