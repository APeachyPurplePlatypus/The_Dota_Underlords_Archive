#pragma once
// src: RTTI (.?AVCAnimGraphSaveRestoreOps@@ in server.dll:0x6eff40, 82 B, exact-refs).
// Standalone Source 2 server CAnimGraphSaveRestoreOps::Save header
// (reads frozen source2/client_anim_graph_save_restore_ops.h read-only).

#include "source2/client_anim_graph_save_restore_ops.h"

class CAnimGraphSaveRestoreOpsServer : public CAnimGraphSaveRestoreOps {
public:
    void Save(const CAnimGraphFieldSlot* pSlot, void* pSave); // src: server.dll:0x6eff40 (82 B)
};
