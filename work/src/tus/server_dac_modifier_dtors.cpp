// src: RTTI (vtables server.dll:0xcbad08, 0xddbf38, 0xdd11b8, 0xdcc808); schema for the size of CDAC_Modifier.
// Scalar deleting destructors of four modifiers (server.dll, 296 B each). They follow from the members; the vtables come with the
// factory function that creates each class (CModifierFactory<T>::CreateNewModifier, addresses below).
// Open: the four factory functions. The shipped ones have the constructor of CDAC_Modifier inline, dac_modifier.h only declares it.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/server_dac_modifier_dtors.h"
#include "source2/modifier_factory_isinstance.h"
#include "source2/tier1/convar.h"

extern ConVar dac_ability_void_spirit_dissimilate_exit_animation_duration; // src: server.dll:0x126fae0, name string of its constructor call 0x372c

inline CDAC_Modifier_VoidSpirit_Dissimilate::CDAC_Modifier_VoidSpirit_Dissimilate()
    : m_flPhaseThinkInterval(dac_ability_void_spirit_dissimilate_exit_animation_duration.GetFloat()) {}

template CDAC_Modifier* CModifierFactory<CDAC_Modifier_VoidSpirit_Dissimilate>::CreateNewModifier(); // server.dll:0x1e1850, destructor 0x1f8130
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Synergy_Magus>::CreateNewModifier();          // server.dll:0x367570, destructor 0x3770b0
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Synergy_Rogue>::CreateNewModifier();          // server.dll:0x367840, destructor 0x377be0
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Synergy_DemonHunter>::CreateNewModifier();    // server.dll:0x369cd0, destructor 0x3784a0
