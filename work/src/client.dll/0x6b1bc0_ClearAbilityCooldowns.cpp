// The function object that clears the ability cooldowns of a client unit.
// src: RTTI .?AV?$_Func_impl_no_alloc@V<lambda_45edb9054e0ec6da7efac8d205525caa>@@XHPEAVC_DAC_NPC@@@std@@, created in
//      client.dll:0x67da50. The original is a lambda; guess: its name here
#include <functional>

#include "source2/client_dac_npc.h"
#include "dac_gamemessages.pb.h"

struct ClearAbilityCooldowns {
    // The first argument, a number, is not used.
    void operator()(int, C_DAC_NPC* pUnit) const {
        if (pUnit) {
            pUnit->m_flCooldownRatio = 0.0f;
            pUnit->m_vecAbilityCooldowns.RemoveAll();
        }
    }
};

// client.dll:0x6b1bc0 (117 B): _Do_call
template class std::_Func_impl_no_alloc<ClearAbilityCooldowns, void, int, C_DAC_NPC*>;
