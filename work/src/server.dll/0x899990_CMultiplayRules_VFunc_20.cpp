// src: public Source SDK game/shared/multiplay_gamerules.cpp CMultiplayRules::Init; RTTI CMultiplayRules vtable slot 20.
#define GAME_DLL
#include "source2/server_entities.h"

// server.dll:0x85f180
bool CGameRules::Init() {
    RefreshSkillData(true);
    return true;
}

// server.dll:0x899990 (40 B)
bool CMultiplayRules::Init() {
    // Initialize the custom response rule dictionaries.
    InitCustomResponseRulesDicts();

    return CGameRules::Init();
}
