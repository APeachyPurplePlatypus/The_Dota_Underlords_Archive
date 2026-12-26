// src: RTTI CPlayerInfo, secondary IPlayerInfo vtable slot 17.
// src: guess - SDK GetPlayerMins forwards to CBasePlayer slot 416.
#include "source2/server_playerinfo.h"

Vector CPlayerInfo::GetPlayerMins()
{
    return m_pParent->GetPlayerMins();
}
