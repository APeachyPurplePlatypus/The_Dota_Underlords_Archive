// src: str "CDecalGameSystem::LoopInit", "DecalGameSystemManifest_client"; slot 3 of the vtable client.dll:0xe86430
#include "source2/client_decal_game_system.h"
#include "source2/interfaces/iresourcesystem.h"

// guess: names. The parameter of the slot; the public SDK's message has the config of the loop in front
struct EventGameInit_t {
    void* m_pConfig;
    IPrerequisiteRegistry* m_pPrerequisites; // +0x08
};

void CDecalGameSystem::LoopInit(const EventGameInit_t& msg) {
    CResourceManifestPrerequisite* pManifest = new CResourceManifestPrerequisite();
    m_pManifest = pManifest;
    pManifest->AddManifest(g_pResourceSystem->CreateNamedResourceManifest("DecalGameSystemManifest_client", 0, "CDecalGameSystem::LoopInit"));
    msg.m_pPrerequisites->RegisterPrerequisite(m_pManifest);
    m_pManifest->AddRef();
}
