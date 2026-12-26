// src: server.dll:0x3be220 / client.dll:0x27d830 (CEnvTimeOfDayPreviewer::`scalar deleting destructor', 228 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/tod_previewer.h"

inline IToolObject::~IToolObject() {}

CEnvTimeOfDayPreviewer::CEnvTimeOfDayPreviewer() = default;

CEnvTimeOfDayPreviewer::~CEnvTimeOfDayPreviewer() {
    int idx = -1;
    for (int i = 0; i < s_Previewers.m_Size; ++i) {
        if (s_Previewers.m_Memory.m_pMemory[i] == this) {
            idx = i;
            break;
        }
    }
    if (idx != -1) {
        s_Previewers.FastRemove(idx);
    }
    if (s_Previewers.m_Size == 0) {
        g_pToolObjMgr->Unregister(g_pTodPreviewerHandle);
        g_pTodPreviewerHandle = nullptr;
    }
}
