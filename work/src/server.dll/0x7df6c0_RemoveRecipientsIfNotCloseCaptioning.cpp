// src: str "closecaption"; public Source SDK game/server/baseentity.cpp CBaseEntity::RemoveRecipientsIfNotCloseCaptioning
#include <stdlib.h>
#include "source2/entity_index_in_use.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/server_recipient_filter.h"

// src: public Source SDK CBaseEntity::Instance(int)
inline CBaseEntity* EntityInstance(CEntityIndex nIndex) { return EntityInUseByIndex(&g_pWorldEntitySystem->m_EntityList, nIndex); }

// server.dll:0x7df6c0
// Removes every recipient whose client has close captions turned off.
void RemoveRecipientsIfNotCloseCaptioning(CRecipientFilter& filter) {
    int c = filter.GetRecipientCount();
    for (int i = c - 1; i >= 0; --i) {
        CEntityIndex playerIndex = filter.GetRecipientIndex(i);

        CBasePlayer* player = static_cast<CBasePlayer*>(EntityInstance(playerIndex));
        if (!player)
            continue;

        const char* cvarvalue = engine->GetClientConVarValue(playerIndex.Get(), "closecaption");
        if (!cvarvalue[0])
            continue;

        // No close captions?
        int value = atoi(cvarvalue);
        if (value == 0)
            filter.RemoveRecipient(player);
    }
}
