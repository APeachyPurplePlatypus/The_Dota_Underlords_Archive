// src: guess - client.dll:0x6289b0, slot 214 skips frame advance when any modifier freezes the unit.
#include "source2/client_dac_npc.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_modifier_data.h"
#include "source2/client_modifier_names.h"

static int GetValueForLevel(const CUtlVector<int>& values, int level) {
    if (!values.Count())
        return 0;
    level = level <= values.Count() - 1 ? level : values.Count();
    int index = level - 1;
    return index < 0 ? values[0] : values[index];
}

void C_DAC_NPC::UpdateClientSideAnimation() {
    for (const C_DAC_NPC_Modifier_t* modifier : m_vecModifiers) {
        const DAC_ModifierData_t* data = g_pDACGameManager->FindModifierDefinitionByName(
            GetModifierName(modifier->m_nModifierNameID));
        if (data && GetValueForLevel(data->m_vecFrozen, modifier->m_nLevel) == 1)
            return;
    }
    StudioFrameAdvance(1);
}
