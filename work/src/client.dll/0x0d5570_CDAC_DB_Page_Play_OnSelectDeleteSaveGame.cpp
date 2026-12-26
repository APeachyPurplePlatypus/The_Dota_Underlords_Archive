// src: RTTI (.?AVCDAC_DB_Page_Play@@ in client.dll, ctor 0x0d24b0, handler registered at 0x0d2945)
//      str "ResumeOrDelete" @ 0xd18288, "DeleteSaveGameSelected" @ 0xd18c90, "ResumeSaveGameSelected" @ 0xd18250
//      client.dll:0x0d5570 (79 B) - CDAC_DB_Page_Play::OnSelectDeleteSaveGame

#include <stddef.h>
#include <stdint.h>
#include "source2/client_panorama_play_recommended_handlers.h"

class CDAC_DB_Page_PlayEx : public CDAC_DB_Page_Play {
public:
    // src: ctor client.dll:0x0d24ea..0x0d255a initializes +0x20..+0x3d
    int32_t m_nPageFlags;          // +0x20
    int32_t m_nPageState;          // +0x24
    bool m_bPageVisible;           // +0x28
    int32_t m_nTurboMatchType;     // +0x2c
    int32_t m_nTurboQueueType;     // +0x30
    int32_t m_nStandardMatchType;  // +0x34
    int32_t m_nStandardQueueType;  // +0x38
    bool m_bDeleteSaveGame;        // +0x3c
    bool m_bSaveGamePromptActive;  // +0x3d
};
static_assert(offsetof(CDAC_DB_Page_PlayEx, m_bDeleteSaveGame) == 0x3c, "m_bDeleteSaveGame offset");

// src: str "ResumeOrDelete", "DeleteSaveGameSelected", "ResumeSaveGameSelected" (client.dll:0x0d5570)
bool CDAC_DB_Page_Play_OnSelectDeleteSaveGame(CDAC_DB_Page_PlayEx* pSelf, bool bDelete) {
    if (bDelete) {
        pSelf->m_pPanel->SwitchClass("ResumeOrDelete", "DeleteSaveGameSelected");
    } else {
        pSelf->m_pPanel->SwitchClass("ResumeOrDelete", "ResumeSaveGameSelected");
    }
    pSelf->m_bDeleteSaveGame = bDelete;
    pSelf->FUN_000d3750();
    return true;
}
