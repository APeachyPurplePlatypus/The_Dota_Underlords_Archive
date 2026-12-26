// src: str "DAC Units" (client.dll:0xe38358, the spawn group of the unit entities). guess: name of the function.
// Runs again when the HUD exists, if it came too early (m_bUnk775).
#include "source2/client_fake_spawn_group.h"
#include "dac_gamemessages.pb.h"
#include "source2/dac_client_simulation.h"
#include "source2/interfaces/ivengineclient2.h"

extern IVEngineClient2* g_pEngineClient; // src: client.dll:0x118e828

class CDAC_UI_Hud;
extern CDAC_UI_Hud* g_pDACUIHud; // src: client.dll:0x1131c08

// The object at CDACClientSimulation +0xc18. guess: names
class CDACUnitSpawner {
public:
    void SpawnUnits(); // src: client.dll:0x67d410
};

// client.dll:0x673a00
void CDACClientSimulation::LoadUnitSpawnGroup() {
    if (m_hUnitSpawnGroup) {
        CDACUnitSpawner* pSpawner = static_cast<CDACUnitSpawner*>(m_pUnkc18);
        if (pSpawner && m_pMatchState && m_pMatchState->game_state() == 1 && m_pMatchState->round_state() == 2)
            pSpawner->SpawnUnits();
        return;
    }

    if (!g_pDACUIHud) {
        m_bUnk775 = true;
        return;
    }
    m_bUnk775 = false;

    CSpawnGroupDesc desc;
    desc.m_pszName50 = "DAC Units";
    desc.m_nFlags70 = m_nUnk794;
    desc.m_pszName30 = nullptr;
    desc.m_pszName40 = nullptr;
    desc.m_pszName48 = nullptr;
    desc.m_nFlags7C = 2;
    desc.m_bFlag93 = false;
    desc.m_bFlag94 = false;
    m_hUnitSpawnGroup = g_pEngineClient->LoadSpawnGroup(desc);
}
