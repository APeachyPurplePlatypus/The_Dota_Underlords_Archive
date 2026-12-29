// src: RTTI (.?AVC_DACWorldParticleManager@@, vtable slot 22 -> client.dll:0x633840, 288 B, 5 chunks);
//      str "setting.shaderquality" @ 0xd48340, ConVar "r_dota_lowend_objects" @ client.dll:0x1162400
//      ("0 = Force disable, 1 = use video settings, 2 = force enable").
//      guess - C_DACWorldParticleManager::UpdateWorldParticles
// Canonical recipe: game (14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/client_beam_particle_property.h"
#include "source2/client_dac_world_particle_manager.h"
#include "source2/client_dac_worldparticles.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/tier1/convar.h"

extern ConVar r_dota_lowend_objects; // src: client.dll:0x1162400, dyninit 0x03d660 str "r_dota_lowend_objects"

// client.dll:0x633840 (288 B, 5 chunks)
void C_DACWorldParticleManager::UpdateWorldParticles() {
    CDacWpVideoConfigKV* pVideoConfig = g_pDacWpMaterialSystem->GetVideoConfig();
    bool bEnable =
        !(pVideoConfig && pVideoConfig->GetInt("setting.shaderquality", 1) == 0 && r_dota_lowend_objects.GetInt() == 1) &&
        (r_dota_lowend_objects.GetInt() != 0);

    if (m_bLowQuality != bEnable) {
        m_bLowQuality = bEnable;
        m_bSynced = false;
    } else if (m_bSynced) {
        return;
    }

    int nCount = m_vecParticles.m_Size;
    for (int i = 0; i < nCount; ++i) {
        CDACWorldParticleSystem* pParticle = static_cast<CDACWorldParticleSystem*>(
            ClientEntityFromHandle(*reinterpret_cast<const CEntityHandle*>(&m_vecParticles.m_Memory.m_pMemory[i])));
        if (!pParticle) {
            continue;
        }
        if (m_bLowQuality) {
            if (!pParticle->m_hParticleEffect.m_pOwner) {
                pParticle->StartParticleEffect();
            }
        } else {
            if (pParticle->m_hParticleEffect.m_pOwner) {
                reinterpret_cast<CBeamParticleProperty*>(pParticle->m_Particles)
                    ->StopEmissionAndDestroyImmediately(
                        reinterpret_cast<CNewParticleEffect*>(pParticle->m_hParticleEffect.m_pOwner));
            }
        }
    }
    m_bSynced = true;
}
