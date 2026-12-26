// src: RTTI (.?AVCFlexSceneFileManager@@, .?AVCAutoGameSystem@@, .?AVIGameSystem@@,
//      .?AVIFlexSceneFileManager@@ in client.dll & server.dll)
//      str "phonemes" @ 0xe279e8, "phonemes_weak" @ 0xe94270, "phonemes_strong" @ 0xe94260
// Reconstructed Source 2 CFlexSceneFileManager methods (4 RVAs: client.dll + server.dll, +482 B):
//   CFlexSceneFileManager::InitFlexFiles (client:0x8900b0 / server:0x948420, 106 B),
//   CFlexSceneFileManager::~CFlexSceneFileManager (client:0x890450 / server:0x9487c0, 135 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_flexscene.h"

// Instantiates CFlexSceneFileManager vtable & compiler-synthesized deleting dtor ??_GCFlexSceneFileManager@@UEAAPEAXI@Z (0x890450, 135 B)
CFlexSceneFileManager::CFlexSceneFileManager() = default;

// client.dll:0x8900b0 (106 B)
bool CFlexSceneFileManager::InitFlexFiles() {
    FindOrAddFile(nullptr, "phonemes", true);
    FindOrAddFile(nullptr, "phonemes_weak", true);
    FindOrAddFile(nullptr, "phonemes_strong", true);
    LoadAllSceneFiles(nullptr);
    return true;
}
