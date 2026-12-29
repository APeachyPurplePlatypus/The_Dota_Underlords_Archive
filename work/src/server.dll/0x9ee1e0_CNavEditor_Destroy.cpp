// src: RTTI .?AVCNavEditor@@ (vtable server.dll:0xfac5f8, slot 0 = 0x9ee1e0), allocation size 0x150 at server.dll:0xa18c79
// guess: Destroy (deletes this).
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/server_nav_editor.h"

// server.dll:0x9ee1e0 (276 B, 3 chained unwind chunks)
void CNavEditor::Destroy() {
    delete this;
}
