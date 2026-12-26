// client.dll:0x633be0 (289 B): appends one ability cooldown to C_DAC_NPC::m_vecAbilityCooldowns (+0xa00).
// src: its caller client.dll:0x623d9a copies the repeated field ability_cooldowns; the element gets the vtable 0xdc22d8 of
//      CMsgUnitAbilityCooldown (RTTI). The generated copy constructor is expanded, so the generated source is part of this one.
#include "source2/client_dac_npc.h"
#include "dac_gamemessages.pb.cc"

template int CUtlVector<CMsgUnitAbilityCooldown>::AddToTail(const CMsgUnitAbilityCooldown&);
