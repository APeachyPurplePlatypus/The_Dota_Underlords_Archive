#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_npc.h"
#include "source2/client_dac_combat_clock.h"
#include "source2/client_modifier_names.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_modifier_data.h"
#include "source2/tier0_memalloc.h"

// src: guess - one-based synergy levels, as in GetProjectileModel (client.dll:0x627490).
static const CUtlString& GetModifierSound(const DAC_ModifierData_t& definition, int level) {
    const auto& sounds = definition.m_vecSoundName;
    if (!sounds.Count())
        return CUtlString::GetEmptyString();
    const int clampedLevel = level > sounds.Count() - 1 ? sounds.Count() : level;
    if (clampedLevel - 1 < 0)
        return sounds[0];
    return sounds[clampedLevel - 1];
}

// src: guess - client.dll:0x626320, called by CDACCS_Combat::OnModifierCreate.
void C_DAC_NPC::OnModifierCreated(const CMsgCombatEvent_ModifierCreate& msg) {
    bool found = false;
    for (auto* active : m_vecModifiers) {
        if (active->m_nEntIndex == msg.modifier_entindex()) {
            found = true;
            break;
        }
    }

    if (!found) {
        auto* modifier = new C_DAC_NPC_Modifier_t;
        modifier->m_nEntIndex = msg.modifier_entindex();
        m_vecModifiers.AddToTail(modifier);

        const char* name = GetModifierName(msg.modifier_id());
        if (const auto* definition = g_pDACGameManager->FindModifierDefinitionByName(name)) {
            const CUtlString& sound = GetModifierSound(*definition, msg.synergy_level());
            if (!sound.IsEmpty()) {
                int entityIndex;
                QueryEntityIndex(&entityIndex);
                uint32_t guid;
                modifier->m_SoundEvent.m_nGuid =
                    *g_pSoundOpSystem->StartSoundEvent(&guid, sound.Get(), entityIndex, false);
            } else {
                modifier->m_SoundEvent.m_nGuid = 0;
            }
        }

        modifier->m_flStartTime = ReadDACCombatTime();
        modifier->m_flDuration = msg.duration();
        modifier->m_nModifierNameID = msg.modifier_id();
        modifier->m_nLevel = msg.synergy_level();
    }

    UpdateModifierEffects();
    UpdateModel();
    UpdateAnimationState();
}
