// src: str "CPointClientCommand" input table ("InputCommand" / "Command"); public Source SDK game/server/client.cpp
//      CPointClientCommand::InputCommand.
#include "source2/entity_io.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/server_entities.h"

extern bool g_bInCommentaryMode; // src: server.dll:0x12b4308

class CPointClientCommand : public CPointEntity {
public:
    void InputCommand(inputdata_t& inputdata);
};

inline int EntIndex(CBaseEntity* pEntity) {
    int nEntIndex;
    pEntity->QueryEntIndex(&nEntIndex);
    return nEntIndex;
}

// server.dll:0x7fdaf0 (309 B)
void CPointClientCommand::InputCommand(inputdata_t& inputdata) {
    if (!InputValueString(inputdata.value)[0])
        return;

    int nClient = 0;
    if (gpGlobals->m_nMaxClients == 1) {
        nClient = 1;
    } else {
        // In multiplayer, send it back to the activator
        CBasePlayer* pPlayer = g_pGameRules->PlayerFromEntity(static_cast<CBaseEntity*>(inputdata.pActivator));
        if (pPlayer)
            nClient = EntIndex(pPlayer);

        if (g_bInCommentaryMode && !nClient) {
            // Commentary is stuffing a command in. We'll pretend it came from the first player.
            nClient = 1;
        }
    }

    if (!nClient)
        return;

    engine->ClientCommand(nClient, "%s\n", InputValueString(inputdata.value));
}
