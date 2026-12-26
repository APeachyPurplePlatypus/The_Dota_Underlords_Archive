// src: RTTI .?AVCDebugHistory@@ (server.dll); schema server.dll.json CDebugHistory (base CBaseEntity)
// Reconstructed CDebugHistory::UpdateOnRemove (server.dll:0x81b870, 27 B): reset the history channels, then base removal.
// Compiler: MSVC 14.29.30037, --profile valve, /d2OptimizeMagicStatics- (area recipe).
#include "include/entity_update_on_remove.h"

class CDebugHistory : public CBaseEntity {
public:
    void UpdateOnRemove();
    void ClearHistories(); // FUN_0081bae0
};

// server.dll:0x81b870
void CDebugHistory::UpdateOnRemove() {
    ClearHistories();
    BaseEntity_UpdateOnRemove(this);
}
