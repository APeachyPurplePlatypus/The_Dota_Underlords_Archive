// src: RTTI .?AVC_BaseCombatCharacter@@, .?AVC_BasePlayer@@ (client.dll vtable slot 10), public SDK c_basecombatcharacter.cpp / econ_wearable.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_think_list.h"

#include "../../include/source2/interfaces/igameeventsystem.h"
#include "../../include/source2/interfaces/iscenesystem.h"
#include "../../include/source2/tier1/utldelegate.h"
#include "../../include/source2/tier1/utlvector.h"

extern void Npc_ClientThinkThunk(); // src: client.dll:0x08fbfc

// client.dll:0x7a5380 (376 B)
void C_BaseCombatCharacter::UpdateOnRemove() {
    if (IsEntityInterpolating()) {
        for (int i = 0; i < m_hMyWearables.Count(); ++i) {
            C_EconWearable* pWearable = static_cast<C_EconWearable*>(EntityFromHandle(m_hMyWearables[i]));
            if (pWearable) {
                pWearable->UnEquip(this);
                g_ClientThinkList.SetNextClientThink(pWearable->GetEntityHandle(), {}, &Npc_ClientThinkThunk, -1.0f);
                UTIL_Remove(pWearable);
            }
        }
        m_hMyWearables.Purge();
    }
    if (m_pEyeOcclusionSceneObject) {
        g_pSceneSystem->DeleteSceneObject(m_pEyeOcclusionSceneObject);
        m_pEyeOcclusionSceneObject = nullptr;
    }
    BaseUpdateOnRemove();
}

class CEntityMessageFixAngle;                                    // usermessages.proto, message id 141
extern INetworkMessageInternal* g_pEntityMessageFixAngleBinding; // src: client.dll:0x118d888 guess: name

// client.dll:0x7da650 (440 B)
void C_BasePlayer::UpdateOnRemove() {
    C_BaseCombatCharacter::UpdateOnRemove();
    TurnOffFlashlight();
    CUtlDelegate<bool(const CEntityMessageFixAngle&)> handler(this, &C_BasePlayer::OnFixAngle);
    g_pGameEventSystem->UnregisterGameEventHandlerAbstract(nullptr, handler.GetAbstractDelegate(), g_pEntityMessageFixAngleBinding);
}
