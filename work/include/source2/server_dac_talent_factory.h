#pragma once

#include "server_dac_talent.h"
#include "tier0_memalloc.h"

// src: RTTI - server.dll:0xde5318, slot 4 is 0x351690
class CRandomManaStartCombatTalent : public CDAC_Talent {
public:
    void OnRoundStart(int32_t nTeam) override;
};
static_assert(sizeof(CRandomManaStartCombatTalent) == 0x68, "Random mana talent size");

// src: RTTI - server.dll:0xde53b8, slot 9 is 0xa1640
class CDeepCutsTalent : public CDAC_Talent {
public:
    int32_t Tt09() override;
};
static_assert(sizeof(CDeepCutsTalent) == 0x68, "Deep Cuts talent size");

// src: RTTI - CTalentFactory<CRandomManaStartCombatTalent>
// src: guess - Create allocates the talent and clears its force-active override.
template <class T>
class CTalentFactory {
public:
    virtual CDAC_Talent* Create() {
        return new T;
    }
};
