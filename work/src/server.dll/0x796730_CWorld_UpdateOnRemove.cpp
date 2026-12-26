// src: RTTI .?AVCWorld@@ (server.dll); schema server.dll.json CWorld (base CBaseModelEntity)
// Reconstructed CWorld::UpdateOnRemove (server.dll:0x796730, 25 B): base removal, then clear the world singleton.
// Compiler: MSVC 14.29.30037, --profile valve, /d2OptimizeMagicStatics- (area recipe).
#include "include/entity_update_on_remove.h"

class CWorld : public CBaseModelEntity {
public:
    void UpdateOnRemove();
};

extern CWorld* g_pWorld; // src: server.dll:0x12b3bc8 (written by CWorld ctor/UpdateOnRemove)

// server.dll:0x796730
void CWorld::UpdateOnRemove() {
    BaseEntity_UpdateOnRemove(this);
    g_pWorld = nullptr;
}
