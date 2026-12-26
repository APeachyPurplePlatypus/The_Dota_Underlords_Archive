// src: RTTI - client.dll:0xe6cec8, CGameSystemReallocatingFactory<C_GameInstructorGameSystem, C_GameInstructorGameSystem>
#include "source2/gamesystem_factory.h"
#include "source2/client_game_instructor.h"

class C_GameInstructorGameSystem;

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
