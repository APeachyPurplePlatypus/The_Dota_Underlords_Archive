// src: RTTI .?AVCPhysSaveRestoreBlockHandler@@ slot 7; public Source SDK physics_saverestore.cpp.
#define CLIENT_DLL
#include "source2/client_entity_handle_lookup.h"
#include "source2/phys_saverestore_handler.h"
#include "source2/physics_game_system.h"
#include "source2/server_phys_world.h"

// client.dll:0x874020 (325 B)
void CPhysSaveRestoreBlockHandler::Restore(IPhysSaveRestoreReader* pRestore, int nSpawnGroup, bool createPlayers) {
    if (!m_fDoLoad)
        return;

    IPhysicsSpawnGroupWorld* pWorld = g_pPhysicsGameSystem->GetWorld(WorldGroupId_t(), 0)->m_pWorld;
    if (pWorld) {
        physprerestoreparams_t params;
        params.recreatedObjectCount = 1;
        params.recreatedObjectList[0].pNewObject = GetFirstPhysicsWorld()->GetWorldObject(0);
        params.recreatedObjectList[0].pOldObject = m_SaveHeader.pWorldObject;
        pWorld->PreRestore(params);
    }

    PhysObjectHeader_t header;
    while (m_SaveHeader.nSaved--) {
        pRestore->ReadAll(&header, &g_PhysObjectHeaderDataMap);
        pRestore->StartBlock();
        if (header.hEntity.IsValid() && ClientEntityFromHandle(header.hEntity))
            RestoreBlock(pRestore, header);
        pRestore->EndBlock();
    }
}
