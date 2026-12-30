// src: public SDK game/client/c_baseplayer.cpp, C_BasePlayer::GetUserID.
// src: schema - networkbasetypes.proto, CMsgPlayerInfo.userid.
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/client_player_info.h"

int C_BasePlayer::GetUserID() {
    CMsgPlayerInfo info;
    int entityIndex;
    QueryEntityIndex(&entityIndex);
    if (!g_pEngineClient->GetPlayerInfo(entityIndex, &info))
        return -1;
    return info.userid();
}
