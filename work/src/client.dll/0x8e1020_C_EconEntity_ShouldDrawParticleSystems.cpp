// src: RTTI (.?AVC_EconEntity@@, vtable 0xeabbc8 slot 274 client.dll:0x8e1020);
//      public Source SDK game/shared/econ/econ_entity.cpp (C_EconEntity::ShouldDrawParticleSystems)
#include "source2/client_base_entity_ops.h"
#include "source2/client_entity_handle_lookup.h"

static const int OBS_MODE_NONE = 0;   // src: public SDK shareddefs.h
static const int OBS_MODE_IN_EYE = 4; // src: public SDK shareddefs.h

// client.dll:0x8e1020 (566 B, 4 chunks)
bool C_EconEntity::ShouldDrawParticleSystems() {
    if (!ShouldDraw()) {
        return false;
    }

    if (g_pLocalPlayer) {
        C_BasePlayer* pLocalPlayer = g_pLocalPlayer;
        C_BaseEntity* pDrawEntity = this;
        if (pLocalPlayer == ClientSystemEntityFromHandle(m_hOwnerEntity)) {
            const CBaseHandle* pViewModels = reinterpret_cast<const CBaseHandle*>(&pLocalPlayer->m_hViewModel);
            // Expanded C_BasePlayer::GetViewModel(0) (client.dll:0x7df5d0), as in 0x7dede0 / 0x7da880.
            C_BaseEntity* pViewModel = ClientEntityFromHandle(pViewModels[0]);
            if (pLocalPlayer->GetObserverMode() == OBS_MODE_IN_EYE) {
                C_BaseEntity* pTarget = pLocalPlayer->GetObserverTarget();
                if (pTarget && pTarget->IsPlayer()) {
                    C_BasePlayer* pObserved = static_cast<C_BasePlayer*>(pTarget);
                    if (pObserved != pLocalPlayer && pObserved->GetObserverMode() == OBS_MODE_NONE) {
                        pViewModel = pObserved->GetViewModel(0);
                    }
                }
            }
            if (pViewModel && !pLocalPlayer->ShouldDrawLocalPlayer()) {
                C_BaseEntity* pLocalViewModel = ClientEntityFromHandle(pViewModels[0]);
                if (pLocalPlayer->GetObserverMode() == OBS_MODE_IN_EYE) {
                    C_BaseEntity* pTarget = pLocalPlayer->GetObserverTarget();
                    if (pTarget && pTarget->IsPlayer()) {
                        C_BasePlayer* pObserved = static_cast<C_BasePlayer*>(pTarget);
                        if (pObserved != pLocalPlayer && pObserved->GetObserverMode() == OBS_MODE_NONE) {
                            pLocalViewModel = pObserved->GetViewModel(0);
                        }
                    }
                }
                pDrawEntity = pLocalViewModel;
            }
        }
        if (!pDrawEntity->ShouldDraw()) {
            return false;
        }
    }
    return true;
}
