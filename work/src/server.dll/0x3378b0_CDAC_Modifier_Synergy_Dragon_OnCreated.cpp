// src: RTTI CDAC_Modifier_Synergy_Dragon, server.dll 0x3378b0
#include "../server.dll/include/i2_dac_modifier_synergy.h"
#include "source2/server_dac_synergy_lookup.h"
#include "source2/tier1/keyvalues.h"
#include "../server.dll/include/gm1_dac_entity_lookup.h"

class CDACGameRules;
extern CDACGameRules* g_pDACGameRules; // src: server.dll:0x12b5fc0

class CDAC_Modifier_Synergy_Dragon : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;
};

// src: guess - resolve the modifier's unit, create an ability, and append its handle.
CDAC_NPC* Server_ModifierGetCasterHelper(CDAC_Modifier* pSelf); // src: server.dll:0x0f2940
CDAC_Ability* CreateAbilityByName(const char* name, CDAC_NPC* owner); // src: server.dll:0x0c8ec0
void AddAbilityToUnit(CDAC_NPC* unit, CDAC_Ability* ability); // src: server.dll:0x2bdfa0

// src: guess - unit data lookup guarded by game rules.
static const DACUnitDef* GetUnitDef(const CDAC_NPC* unit)
{
    return g_pDACGameRules ? g_pDACGameManager->FindUnitDefinition(unit->m_nUnitID) : nullptr;
}

// src: guess - OnCreated (slot 68) grants extra abilities at the first Dragon level.
void CDAC_Modifier_Synergy_Dragon::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    if (GetSynergyLevel() != 1)
        return;

    const DACUnitDef* def = GetUnitDef(GetModifierParent(this));
    for (const char* const& name : def->m_vecExtraAbilities) {
        CDAC_NPC* caster = Server_ModifierGetCasterHelper(this);
        CDAC_Ability* ability = CreateAbilityByName(name, caster);
        if (ability) {
            int rank = Server_ModifierGetCasterHelper(this)->m_nRank;
            ability->SetLevel(rank < 1 ? 1 : rank);
            ability->OnOwnerSpawned();
            AddAbilityToUnit(Server_ModifierGetCasterHelper(this), ability);
        }
    }
}
