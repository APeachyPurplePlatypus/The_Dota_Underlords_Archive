// src: RTTI - client.dll:0xe6cec8, CGameSystemReallocatingFactory<C_GameInstructorGameSystem, C_GameInstructorGameSystem>
#include "source2/gamesystem_factory.h"
#include "source2/client_game_instructor.h"

// Incomplete: the class also overrides ClientUpdate (client.dll:0x7f89a0). The override follows when IGameSystem names that slot.
class C_GameInstructorGameSystem : public CAutoGameSystem { // src: RTTI .?AVC_GameInstructorGameSystem@@, vtable client.dll:0xe6cc90
};

// src: guess - factory slot 0 initializes each local player's instructor.
template <>
bool CGameSystemReallocatingFactory<C_GameInstructorGameSystem>::Init()
{
    for (int slot = 0; slot < 1; ++slot)
    {
        if (!g_GameInstructors[slot].Init())
            return false;
    }
    return true;
}
