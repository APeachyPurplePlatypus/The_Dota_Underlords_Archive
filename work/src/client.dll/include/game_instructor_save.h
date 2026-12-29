#pragma once

#include "source2/client_game_instructor.h"
#include "source2/csave_block_ops.h"

// src: RTTI - client.dll:0x7fb230, CGameInstructorSaveRestoreBlockHandler
class CGameInstructorSaveRestoreBlockHandler {
public:
    void Save(ISaveFull* save);
};
