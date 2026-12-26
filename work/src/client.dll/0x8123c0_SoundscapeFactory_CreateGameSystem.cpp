// src: RTTI - client.dll 0x8123c0, reallocating soundscape factory.
#include "source2/client_soundscape_system.h"

template C_SoundscapeSystem*
CGameSystemReallocatingFactory<C_SoundscapeSystem>::CreateGameSystem();
