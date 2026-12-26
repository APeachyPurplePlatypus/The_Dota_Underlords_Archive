#pragma once

#include "server_dac_modifier_jull_happyhour.h"

#include "server_dac_modifier_simple_vanish.h"

// src: RTTI CDAC_Modifier_Assassin_TemplarAssassin
class CDAC_Modifier_Assassin_TemplarAssassin : public CDAC_Modifier_Assassin_SimpleVanish {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x18e740
    void OnDestroy() override;
};
