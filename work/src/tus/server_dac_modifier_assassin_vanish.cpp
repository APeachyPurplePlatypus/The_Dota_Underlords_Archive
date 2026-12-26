// src: RTTI of the classes, vtable slot 68 (OnCreated); constants of server.dll. The callee 0x18d460 is slot 68 of the shared base.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/server_dac_modifier_templar_assassin.h"
#include "source2/server_dac_modifier_assassin_vanish.h"

// Shared by the vtable of CDAC_Modifier_Assassin_PhantomAssassin.
// server.dll:0x18e480 (38 B)
void CDAC_Modifier_Assassin_Faceless_Void_Chronocube_Ejection::OnCreated(KeyValues* pKV)
{
    CDAC_Modifier_Assassin_SimpleVanish::OnCreated(pKV);
    SetDuration(0.0f, true);
}

// server.dll:0x18e4c0 (43 B)
void CDAC_Modifier_Assassin_EmberSpirit::OnCreated(KeyValues* pKV)
{
    CDAC_Modifier_Assassin_SimpleVanish::OnCreated(pKV);
    SetDuration(0.2f, true);
}

// server.dll:0x18e6d0 (43 B)
void CDAC_Modifier_Assassin_AntiMage::OnCreated(KeyValues* pKV)
{
    CDAC_Modifier_Assassin_SimpleVanish::OnCreated(pKV);
    SetDuration(0.05f, true);
}

// server.dll:0x18e740 (43 B)
void CDAC_Modifier_Assassin_TemplarAssassin::OnCreated(KeyValues* pKV)
{
    CDAC_Modifier_Assassin_SimpleVanish::OnCreated(pKV);
    SetDuration(0.75f, true);
}
