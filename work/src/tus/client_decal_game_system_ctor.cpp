// CDecalGameSystem::CDecalGameSystem and the two hash constructors that only it calls.
// src: RTTI .?AVCDecalGameSystem@@ (vtable client.dll:0xe86430); the names and help texts of the six console commands;
//      client.dll:0x851370, the factory, calls the constructor.
// link: the hash constructors keep only the bucket count as an argument, the other four are the same constants in every call.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_decal_game_system.h"
#include "source2/interfaces/iapplication.h"
#include "source2/tier1/keyvalues.h"
#include "source2/tier1/utldefops.h"

// guess: names
bool SkeletonInstanceDecalsEqual(const SkeletonInstanceDecals_t& a, const SkeletonInstanceDecals_t& b); // client.dll:0x83d160
unsigned int SkeletonInstanceDecalsKey(const SkeletonInstanceDecals_t& decals);                         // client.dll:0x83d180
bool DecalMaterialIndexEqual(const DecalMaterialIndex_t& a, const DecalMaterialIndex_t& b);                      // client.dll:0x83d1d0
unsigned int DecalMaterialIndexKey(const DecalMaterialIndex_t& entry);                                        // client.dll:0xc34f0

CDecalGameSystem::CDecalGameSystem()
    : m_DebugCommand(this, "cl_decal_debug", &CDecalGameSystem::OnDebugVisualizerCommand, "Toggles client decal debug visualization"),
      m_ShootCommand(this, "cl_decal_shoot", &CDecalGameSystem::ShootDecalCommand, "Shoots a client-side decal"),
      m_ClearAllCommand(this, "r_cleardecals", &CDecalGameSystem::ClearAllDecalsCommand, "Clears all decals"),
      m_ClearWorldCommand(this, "cl_decal_clear_world", &CDecalGameSystem::ClearWorldDecalsCommand, "Clears world decals"),
      m_ClearAllEntitiesCommand(this, "cl_decal_clear_all_entities", &CDecalGameSystem::ClearAllEntityDecalsCommand, "Clears decals from all entities"),
      m_PrintInfoCommand(this, "r_printdecalinfo", &CDecalGameSystem::PrintDecalInfoCommand, "Prints info about decals currently in the scene"),
      m_DecalMaterialIndices(64, 0, 0, &DecalMaterialIndexEqual, &DecalMaterialIndexKey),
      m_UnskinnedDecals(1024, 0, 0, &SkeletonInstanceDecalsEqual, &SkeletonInstanceDecalsKey),
      m_BoneDecals(128, 0, 0, &SkeletonInstanceDecalsEqual, &SkeletonInstanceDecalsKey),
      m_flDefaultTextureScale(0.25f),
      m_bLoadedMappings(false),
      m_WarnedDecals(DefLessFunc(int)) {
    m_pManifest = nullptr;
    for (int i = 0; i < DECAL_VB_COUNT; ++i) {
        m_pVertexBuffers[i] = nullptr;
        m_pSceneObjects[i] = nullptr;
        m_nVBSlotsUsed[i] = 0;
    }
    m_pIndexBuffer = nullptr;
    KeyValues* pGameInfo = static_cast<KeyValues*>(g_pApplication->GetAppSystemInterface());
    m_flDefaultTextureScale = pGameInfo->GetFloat("Hammer/DefaultTextureScale", m_flDefaultTextureScale);
}
