// src: RTTI CPlayerInfo, secondary IPlayerInfo vtable slot 18.
// src: guess - SDK GetPlayerMaxs forwards to CBasePlayer slot 417.
#include "source2/server_playerinfo.h"

Vector CPlayerInfo::GetPlayerMaxs()
{
    return m_pParent->GetPlayerMaxs();
}
