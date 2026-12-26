// src: RTTI CDAC_NPC_Bloodseeker (base CDAC_NPC; vtable slot 7 = server.dll:0x2c92a0); str "modifier_bloodseeker_movement",
//      "duration"; CEntityInstance::Spawn (slot 7 base server.dll:0xb1a440 runs the "Spawn" script hook)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_NPC_Bloodseeker : public CDAC_NPC {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;
};

// server.dll:0x2c92a0 (239 B)
void CDAC_NPC_Bloodseeker::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_NPC::Spawn(pKeyValues);
    KeyValues kv("modifier_bloodseeker_movement");
    kv.SetFloat("duration", -1.0f);
    AddNewModifier(this, nullptr, "modifier_bloodseeker_movement", &kv, false);
}
