#define SOURCE2_NO_GLOBAL_DELETE // the record is freed by the global sized delete (client.dll:0x5ea4bc)
#include "source2/client_recipient_filter.h"
#include "source2/client_entity_by_index.h"
#include "source2/client_entity_think.h"
#include "source2/tagged_anim_effect.h"
#include "source2/particleslib_prop.h"

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040

// src: guess - the client constructs the local filter, but the emitter stops by GUID alone.
static void StopSoundEvent(const IRecipientFilter&, const SndOpEventGuid_t& sound) {
    g_pSoundEmitterSystem->StopSoundGuid({static_cast<uint32_t>(sound.m_nGuid)});
}

const int ALL_TAGS = -2; // guess: name; client.dll:0x5ea240

// src: guess - client.dll:0x5ea1f0 stops animation effects selected by tag.
void C_BaseAnimating::StopTaggedAnimEffects(int nTag) {
    TaggedAnimEffect_t* pPrevious = nullptr;
    TaggedAnimEffect_t* pEffect = m_pTaggedAnimEffects;
    while (pEffect) {
        TaggedAnimEffect_t* pNext;
        if (nTag != ALL_TAGS && pEffect->m_nTag != nTag) {
            pNext = pEffect->m_pNext;
            pPrevious = pEffect;
        } else {
            if (pEffect->m_hSound.m_nGuid != 0)
                StopSoundEvent(CLocalPlayerFilter(), pEffect->m_hSound);

            if (pEffect->m_hParticles) {
                auto* pParticles = reinterpret_cast<CParticleProperty*>(m_Particles);
                pParticles->StopEmission(pEffect->m_hParticles, false, false, pEffect->m_bStopInstantly, !pEffect->m_bStopInstantly);
            }

            if (pEffect->m_nEntityIndex.Get() != -1) {
                C_BaseEntity* pEntity = ClientEntityByIndex(&g_pGameEntitySystem->m_EntityList, pEffect->m_nEntityIndex);
                // SUB_Remove is dispatched through slot 132 by the member thunk at client.dll:0x6166d4.
                Entity_SetThink(pEntity, static_cast<ENTITYTHINKPTR>(&C_BaseEntity::v132), 0.0f, CUtlStringToken(), nullptr);
                Entity_SetNextThink(pEntity, ReadClientCurTime(), CUtlStringToken());
            }

            if (!pPrevious)
                m_pTaggedAnimEffects = pEffect->m_pNext;
            else
                pPrevious->m_pNext = pEffect->m_pNext;
            pNext = pEffect->m_pNext;
            delete pEffect;
        }
        pEffect = pNext;
    }
}
