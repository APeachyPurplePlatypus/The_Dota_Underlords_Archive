#pragma once

#include "source2/client_instructor_caption_concommands.h"
#include "source2/csave_block_ops.h"

// src: guess - client.dll:0x10b96ba gates the instructor save block.
extern bool g_bSaveInstructorLessons;

// src: RTTI - client.dll:0x7fb230, CGameInstructorSaveRestoreBlockHandler
class CGameInstructorSaveRestoreBlockHandler {
public:
    void Save(ISaveFull* save);
};
