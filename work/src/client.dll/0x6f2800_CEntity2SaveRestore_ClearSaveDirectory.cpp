#include "source2/entity2saverestore.h"
#include "source2/saverestore_filesystem.h"

// src: str "*.hl?" at client.dll:0xe4b62c, referenced by the table at 0xe51ef0
static const char* const s_saveWildcards[] = { "*.hl?" };

// src: guess - CEntity2SaveRestore slot 11 clears matching files under SAVE/
void CEntity2SaveRestore::ClearSaveDirectory() {
    constexpr const char* savePath = "SAVE/";
    CUtlString saveDirectory(savePath);
    ISaveRestoreFileSystem& fileSystem = g_SaveRestoreFileSystem;
    for (int i = 0; i < _countof(s_saveWildcards); ++i) {
        CUtlString wildcard;
        wildcard = saveDirectory + s_saveWildcards[i];
        const char* wildcardPath = wildcard.Get();
        fileSystem.DirectoryClear(wildcardPath, m_sSavePathID.Get());
    }
}
