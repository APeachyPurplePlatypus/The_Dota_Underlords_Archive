// server.dll:0x948490 / client.dll:0x890120 (298 B): CFlexSceneFileManager::Shutdown
// src: RTTI CFlexSceneFileManager (vtable slot 2, IGameSystem::Shutdown); public Source SDK flexscenefilemanager
#define SOURCE2_FLEX_SCENE_FILE_DICT
#include "source2/client_flexscene.h"
#include "source2/filesystem.h"

void CFlexSceneFileManager::Shutdown() {
    for (int i = m_FileList.m_Elements.FirstInorder(); i != m_FileList.InvalidIndex(); i = m_FileList.m_Elements.NextInorder(i))
        filesystem->FreeOptimalReadBuffer(m_FileList.m_Elements[i]);
    m_FileList.RemoveAll();
}
