// src: RTTI + schema (server.dll), Spawn override at vtable slot 7.
#include "source2/server_abilities.h"

class CDAC_Ability_Enno_EscapeArtist : public CDAC_Ability_Underlord {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;
};
static_assert(sizeof(CDAC_Ability_Enno_EscapeArtist) == 0x538, "Escape Artist size");

void CDAC_Ability_Enno_EscapeArtist::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability_Underlord::Spawn(pKeyValues);

    float flCooldown = GetEffectiveCooldown(-1);
    if (!IsUnderlordAbility())
        flCooldown *= 0.5f;

    StartCooldown(flCooldown);
}
