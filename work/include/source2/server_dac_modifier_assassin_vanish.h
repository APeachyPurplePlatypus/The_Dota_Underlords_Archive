#pragma once
#include "server_dac_modifier_simple_vanish.h"

// src: RTTI of the four classes (server.dll); each one overrides slot 68 to set how long the unit stays away.

class CDAC_Modifier_Assassin_Faceless_Void_Chronocube_Ejection : public CDAC_Modifier_Assassin_SimpleVanish {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x18e480
};

class CDAC_Modifier_Assassin_EmberSpirit : public CDAC_Modifier_Assassin_SimpleVanish {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x18e4c0
};

class CDAC_Modifier_Assassin_AntiMage : public CDAC_Modifier_Assassin_SimpleVanish {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x18e6d0
};
