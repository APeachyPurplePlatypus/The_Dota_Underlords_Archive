#pragma once
// src: RTTI .?AVCDAC_UI_ParticleScenePanel@@ : .?AVCDAC_UI_ScenePanel@@ (vtable client.dll:0xd35df0); constructor stores at
//      client.dll:0x1a306e..0x1a30fd. guess: member and method names.
#include <stddef.h>
#include <stdint.h>

#include "client_dac_ui_underlord_scene_panel.h"
#include "client_particle_system.h"
#include "mathlib/vector.h"
#include "tier1/utlmap.h"
#include "../../src/client.dll/include/w193_entity_lookup.h" // EntityFromHandle

class CDAC_UI_ParticleScenePanel : public CDAC_UI_ScenePanel {
public:
    virtual ~CDAC_UI_ParticleScenePanel(); // src: client.dll:0x1a3130
    void OnSceneLoaded() override;         // slot 81, src: client.dll:0x1a3190 (makes the C_ParticleSystem)

    void RestartScene();                   // src: client.dll:0x1a4320
    bool DestroyScene();                   // slot 83, src: client.dll:0x1a3d20
    void SetParticleName(const char* pszParticleName); // src: client.dll:0x1a3e80 guess: name; builds the scene again

    // Starts the particle system, or remembers to do so when the scene has none yet. src: inline in client.dll:0x1cdb10 and 0x1a4320
    void StartParticles();

    static panorama::CPanoramaSymbol GetStaticPanelType() { return s_symPanelType; } // guess: name

    // Remembers the control point for the particle system and builds the system again. guess: name
    // src: inline in client.dll:0x1763d0 (constructor of CDAC_UI_LeaderboardEntry) and 0x1a27f0..0x1a2fe0
    void SetControlPoint(int nControlPoint, const Vector& vecValue);

    CUtlString m_sParticleName;   // +0x88 constructor null, freed by the destructor (client.dll:0x1a3130) guess: name
    bool m_bStartActive;          // +0x90 constructor true; without it the start waits for StartParticles
    float m_flUnk94;              // +0x94 constructor -1000
    float m_flUnk98;              // +0x98 constructor 100
    float m_flUnk9C;              // +0x9c constructor 1000
    float m_flUnkA0;              // +0xa0 constructor 0
    int32_t m_nUnkA4;             // +0xa4 constructor 0
    CBaseHandle m_hParticleSystem; // +0xa8
    bool m_bReloadBeforeStart;    // +0xac
    bool m_bUnkAD;                // +0xad constructor false
    bool m_bStartPending;         // +0xae

    // guess: class name; the map with the public SDK method that tier1/utlmap.h does not have (as CPhysicsWorldMap)
    class CControlPointMap : public CUtlMap<int, Vector, unsigned short> {
    public:
        // src: public SDK CUtlMap::InsertOrReplace, with the search form of these modules
        unsigned short InsertOrReplace(const int& key, const Vector& insert) {
            const unsigned short i = FindKey(key);
            if (i != InvalidIndex()) {
                Element(i) = insert;
                return i;
            }
            Node_t node;
            node.key = key;
            node.elem = insert;
            return m_Tree.InsertAllowDuplicates(node); // client.dll:0x1b61e0
        }
    };
    CControlPointMap m_mapControlPoints; // +0xb0 guess: name

    static panorama::CPanoramaSymbol s_symPanelType; // src: client.dll:0x10a8fe4 (panel type "DACParticleScenePanel") guess: name
};
static_assert(offsetof(CDAC_UI_ParticleScenePanel, m_bStartActive) == 0x90, "CDAC_UI_ParticleScenePanel::m_bStartActive");
static_assert(offsetof(CDAC_UI_ParticleScenePanel, m_hParticleSystem) == 0xa8, "CDAC_UI_ParticleScenePanel::m_hParticleSystem");
static_assert(offsetof(CDAC_UI_ParticleScenePanel, m_bStartPending) == 0xae, "CDAC_UI_ParticleScenePanel::m_bStartPending");

static_assert(offsetof(CDAC_UI_ParticleScenePanel, m_mapControlPoints) == 0xb0, "CDAC_UI_ParticleScenePanel::m_mapControlPoints");
static_assert(sizeof(CDAC_UI_ParticleScenePanel) == 0xd8, "CDAC_UI_ParticleScenePanel size");

inline void CDAC_UI_ParticleScenePanel::SetControlPoint(int nControlPoint, const Vector& vecValue) {
    m_mapControlPoints.InsertOrReplace(nControlPoint, vecValue);
    OnSceneLoaded();
}

inline void CDAC_UI_ParticleScenePanel::StartParticles() {
    if (m_bReloadBeforeStart)
        OnSceneLoaded();
    if (C_ParticleSystem* pParticles = dynamic_cast<C_ParticleSystem*>(EntityFromHandle(m_hParticleSystem)))
        pParticles->StartParticleSystem();
    else if (!m_bStartActive)
        m_bStartPending = true;
}
