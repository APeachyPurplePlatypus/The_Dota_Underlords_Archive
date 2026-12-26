// src: str "CPointBroadcastClientCommand" input table ("InputCommand" / "Command"); public Source SDK game/server/client.cpp
//      CPointBroadcastClientCommand::InputCommand.
#include "source2/entity_io.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/server_entity_index_lookup.h"

class CPointBroadcastClientCommand : public CPointEntity {
public:
    void InputCommand(inputdata_t& inputdata);
};

// server.dll:0x7fe2a0 (358 B)
void CPointBroadcastClientCommand::InputCommand(inputdata_t& inputdata) {
    if (!InputValueString(inputdata.value)[0])
        return;

    for (int i = 1; i <= gpGlobals->m_nMaxClients; ++i) {
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
        if (!pPlayer)
            continue;
        engine->ClientCommand(i, "%s\n", InputValueString(inputdata.value));
    }
}
