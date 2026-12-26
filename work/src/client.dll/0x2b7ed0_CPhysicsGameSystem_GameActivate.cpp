// CPhysicsGameSystem: constructor client.dll:0x2b6550 and GameActivate client.dll:0x2b7ed0 (vtable slot 8)
// src: RTTI .?AVCPhysicsGameSystem@@; str "%s:  CPhysicsGameSystem::GameActivate\n"
// One /GL source: the constructor refers to the vtable, and the vtable keeps GameActivate reachable, as in the shipped module.
#define CLIENT_DLL
#include "source2/color.h"
#include "source2/interfaces/idebugdrawqueuemanager.h"
#include "source2/interfaces/imaterialsystem2.h"
#include "source2/interfaces/ivphysics2.h"
#include "source2/physics_game_system.h"
#include "source2/tier1/utldefops.h"

extern int LOG_PHYSICS_SYS; // src: client.dll:0x112cb08
// guess: names. Only the constructor writes them.
extern Vector g_vecPhysicsDebugColor;    // src: client.dll:0x1150408
extern Color g_clrPhysicsDebugPrimary;   // src: client.dll:0x114c80c
extern Color g_clrPhysicsDebugSecondary; // src: client.dll:0x114c808


CPhysicsGameSystem::CPhysicsGameSystem()
    : m_mapSpawnGroups(DefLessFunc(uint32_t)),
      m_mapSpawnGroupWorlds(DefLessFunc(CUtlStringToken)),
      m_nUnk98(0),
      m_pUnkB8(nullptr),
      m_pUnk180(nullptr) {
    m_pStepTimes = g_pPhysics2->GetStepTimes();
    m_bFlushPending = false;
    m_pUnkC0 = nullptr;
    g_clrPhysicsDebugPrimary = Color(255, 128, 0, 255);
    g_clrPhysicsDebugSecondary = Color(0, 255, 0, 255);
    g_vecPhysicsDebugColor.Init(0.0f, 1.0f, 0.0f);
}

void CPhysicsGameSystem::GameActivate(const EventGameActivate_t& event) {
    LoggingSystem_IsChannelEnabled(LOG_PHYSICS_SYS, LS_MESSAGE)
        ? LoggingSystem_Log(LOG_PHYSICS_SYS, LS_MESSAGE, "%s:  CPhysicsGameSystem::GameActivate\n", "CL")
        : 0;

    m_hWireframeNoDepthMaterial = g_pMaterialSystem2->FindOrCreateMaterialFromResource("materials/tools/show_collision_geometry_wire_nodepth.vmat");
    m_hWireframeMaterial = g_pMaterialSystem2->FindOrCreateMaterialFromResource("materials/physics/wireframe_basic.vmat");
    m_hWireframeHiddenMaterial = g_pMaterialSystem2->FindOrCreateMaterialFromResource("materials/physics/wireframe_hidden.vmat");
    m_hFlatMaterial = g_pMaterialSystem2->FindOrCreateMaterialFromResource("materials/physics/flat_basic.vmat");

    g_pDebugDrawQueueMgr->AddCallback(CUtlDelegate<void(void*)>(this, &CPhysicsGameSystem::FlushSlot37));
}
