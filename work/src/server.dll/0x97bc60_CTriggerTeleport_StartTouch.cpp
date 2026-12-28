// src: public Source SDK game/server/triggers.cpp CTriggerTeleport::Touch.
#define GAME_DLL
#include "source2/server_trigger.h"
#include "source2/interfaces/idebugoverlay.h"
#include "source2/server_entity_name_search.h"

extern ConVar teleport_trigger_debug; // server.dll:0x128d610

class CTriggerTeleport : public CBaseTrigger {
public:
    void StartTouch(CBaseEntity* pOther) override; // server.dll:0x97bc60 (666 B, slot 117)
    bool GetDestination(CBaseEntity* pOther, Vector vecOrigin, QAngle angAngles, Vector& vecNewOrigin, QAngle& angNewAngles, Vector& vecNewVelocity); // server.dll:0x97a630 (5,667 B); guess: name

    CUtlSymbolLarge m_iLandmark; // +0x7e0
    bool m_bUseLandmarkAngles;   // +0x7e8
    bool m_bMirrorPlayer;        // +0x7e9
};

// server.dll:0x97bc60 (666 B)
void CTriggerTeleport::StartTouch(CBaseEntity* pOther) {
    if (!PassesTriggerFilters(pOther))
        return;

    if (!FindEntityByName(nullptr, m_target, this, pOther, pOther))
        return;

    Vector vecNewOrigin;
    QAngle angNewAngles;
    Vector vecNewVelocity;
    bool bNewVelocity = GetDestination(pOther, pOther->m_pGameSceneNode->GetAbsOrigin(), pOther->m_pGameSceneNode->GetAbsAngles(), vecNewOrigin, angNewAngles, vecNewVelocity);

    if (teleport_trigger_debug.GetBool()) {
        g_pDebugOverlay->AddSphereOverlay(pOther->m_pGameSceneNode->GetAbsOrigin(), 3.0f, 0, 0, 128, 255, 128, 10, 8.0, true, true);
        g_pDebugOverlay->AddSphereOverlay(vecNewOrigin, 3.0f, 0, 0, 255, 128, 128, 10, 8.0, true, true);
        g_pDebugOverlay->AddLineOverlayAlphaRGB(pOther->m_pGameSceneNode->GetAbsOrigin(), vecNewOrigin, 255, 255, 255, 10, true, 8.0);
    }

    pOther->Teleport(&vecNewOrigin, &angNewAngles, bNewVelocity ? &vecNewVelocity : nullptr);
}
