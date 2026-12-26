#pragma once
// Particle effects that follow Panorama panels: the client world owns the effect, an attachment entity stands for the panel.
// src: the same calls in client.dll:0x15c350 (CDAC_UI_Hud), 0x15a6d7, 0x164a10, 0x0dc019
#include "client_entities.h"
#include "client_world.h"
#include "client_worldpanel_scenedesc.h"
#include "interfaces/iscenesystem.h"
#include "panorama/panel2d.h"
#include "particleslib_prop.h"

extern QAngle vec3_angle;            // src: client.dll:0x104a860
extern ISceneSystem* g_pSceneSystem; // src: client.dll:0x111bd68

enum { PATTACH_CUSTOMORIGIN = 2 }; // public SDK particle_parse.h
enum { PATTACH_POINT_UI = 1 };     // guess: name

// The calls of CParticleProperty for panel effects (public SDK names).
class CPanelParticleProperty : public CParticleProperty { // guess: name
public:
    CNewParticleEffect* Create(const char* pszParticleName, int iAttachType, int iAttachmentPoint, int nFlags, Vector vecOriginOffset,
                               void* pExtra); // src: client.dll:0xbc3600
    void AddControlPoint(CNewParticleEffect* pEffect, int iPoint, C_BaseEntity* pEntity, int iAttachType, const char* pszAttachmentName,
                         Vector vecOriginOffset, void* pExtra, QAngle angOffset); // src: client.dll:0xbc2220
};

// guess: name (public SDK C_BaseEntity::ParticleProp)
inline CPanelParticleProperty* GetPanelParticleProp() {
    return reinterpret_cast<CPanelParticleProperty*>(g_pClientWorld->m_Particles);
}

// The entity that stands for the panel as an attachment, created on first use. guess: name
C_BaseEntity* GetPanelAttachmentEntity(panorama::CPanel2D* pPanel); // src: client.dll:0x86a0b0

// guess: name; the panel has its place on the screen (client.dll:0x15c543, 0x15a7d6)
inline bool CanAttachParticles(panorama::CPanel2D* pPanel) {
    return pPanel && pPanel->m_pPanel->BReadyForDisplay() && pPanel->HasBeenLayedOut();
}

// The rest of the collection interface up to the scene object. guess: names of the class and of slot 85
class IParticleCollectionSceneObject : public IParticleCollection {
public:
    virtual void Unk035() = 0; virtual void Unk036() = 0; virtual void Unk037() = 0; virtual void Unk038() = 0; virtual void Unk039() = 0;
    virtual void Unk040() = 0; virtual void Unk041() = 0; virtual void Unk042() = 0; virtual void Unk043() = 0; virtual void Unk044() = 0;
    virtual void Unk045() = 0; virtual void Unk046() = 0; virtual void Unk047() = 0; virtual void Unk048() = 0; virtual void Unk049() = 0;
    virtual void Unk050() = 0; virtual void Unk051() = 0; virtual void Unk052() = 0; virtual void Unk053() = 0; virtual void Unk054() = 0;
    virtual void Unk055() = 0; virtual void Unk056() = 0; virtual void Unk057() = 0; virtual void Unk058() = 0; virtual void Unk059() = 0;
    virtual void Unk060() = 0; virtual void Unk061() = 0; virtual void Unk062() = 0; virtual void Unk063() = 0; virtual void Unk064() = 0;
    virtual void Unk065() = 0; virtual void Unk066() = 0; virtual void Unk067() = 0; virtual void Unk068() = 0; virtual void Unk069() = 0;
    virtual void Unk070() = 0; virtual void Unk071() = 0; virtual void Unk072() = 0; virtual void Unk073() = 0; virtual void Unk074() = 0;
    virtual void Unk075() = 0; virtual void Unk076() = 0; virtual void Unk077() = 0; virtual void Unk078() = 0; virtual void Unk079() = 0;
    virtual void Unk080() = 0; virtual void Unk081() = 0; virtual void Unk082() = 0; virtual void Unk083() = 0; virtual void Unk084() = 0;
    virtual CSceneObject* GetSceneObject() = 0; // slot 85 (+0x2a8)
};

// guess: name
inline CSceneObject* GetEffectSceneObject(CNewParticleEffect* pEffect) {
    return pEffect->m_pCollection ? static_cast<IParticleCollectionSceneObject*>(pEffect->m_pCollection)->GetSceneObject() : nullptr;
}

const uint64_t SCENEOBJECT_FLAG_UI = 0x1000; // guess: name

// guess: name; expanded in client.dll:0x15c6f7, 0x15a947, 0x0dc0bb
inline void SetSceneObjectFlags(CSceneObject* pSceneObject, uint64_t nFlags) {
    uint64_t nOldFlags = pSceneObject->m_nRenderFlags;
    uint64_t nNewFlags = nOldFlags | nFlags;
    if (nOldFlags != nNewFlags) {
        pSceneObject->m_nRenderFlags = nNewFlags;
        g_pSceneSystem->UpdateSceneObjectFlags(pSceneObject);
    }
}
