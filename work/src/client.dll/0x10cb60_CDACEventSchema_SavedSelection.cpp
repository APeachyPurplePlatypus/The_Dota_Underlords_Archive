// src: str "cfg/selected_underlord.lst", "cfg/active_challenge_slot_id.lst", "ObjectiveSlot",
//      "ReadSteamRemoteStorageFile( bufOut, \"%s\" ) -> %f seconds\n"; console variables "dac_selected_underlord_force_none"
//      (registrar client.dll:0xac10), "dac_selected_underlord_backup" (0xabd0) and "dac_active_challenge_slot_id" (0xac50).
// What the player selected in an event: kept in the Steam cloud, with the console variables as the fallback.
// Area game: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include and the two
// protobuf include paths.
#include "dac_gcmessages_client.pb.h"
#include "include/panorama_dispatch_event.h"
#include "include/w181_dac_event_schema.h"
#include "source2/client_steam_cloud_file.h"
#include "source2/dac_event_challenges.h"
#include "source2/dac_item_event_definition.h"
#include "source2/tier1/convar.h"

extern ConVar g_dac_active_challenge_slot_id;      // src: client.dll:0x1147cb0
extern ConVar g_dac_selected_underlord_backup;     // src: client.dll:0x1147b80
extern ConVar g_dac_selected_underlord_force_none; // src: client.dll:0x1147c20

struct DACActiveChallengeUpdated {
    static panorama::CPanoramaSymbol s_symEvent; // src: client.dll:0x10a8b10
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, EventChallengeSlotID_t nSlot); // src: client.dll:0x0f62a0
};

struct DACEventUnderlordUpdated {
    static panorama::CPanoramaSymbol s_symEvent; // src: client.dll:0x10a8afc
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, UnderlordID_t nOldID, UnderlordID_t nNewID); // src: client.dll:0x0c6700
};

// guess: names of the constants
static const char* const ACTIVE_CHALLENGE_SLOT_FILE_NAME = "cfg/active_challenge_slot_id.lst";
static const char* const SELECTED_UNDERLORD_FILE_NAME = "cfg/selected_underlord.lst";
static const int ACTIVE_CHALLENGE_SLOT_FILE_VERSION = 1;
static const int SELECTED_UNDERLORD_FILE_VERSION = 1;
static const int FIRST_UNDERLORD = 1;

// client.dll:0x10cb60 (473 B)
void CDACEventSchema::LoadSelectedUnderlord() {
    if (g_dac_selected_underlord_force_none.GetBool())
        return;

    int nInitialUnderlord = g_dac_selected_underlord_backup.GetInt();
    if (!nInitialUnderlord)
        nInitialUnderlord = FIRST_UNDERLORD;
    m_nSelectedUnderlord.m_Value = nInitialUnderlord;

    CUtlBuffer bufFile;
    if (ReadSteamRemoteStorageFile(bufFile, SELECTED_UNDERLORD_FILE_NAME) && bufFile.GetInt() == SELECTED_UNDERLORD_FILE_VERSION)
        m_nSelectedUnderlord.m_Value = bufFile.GetInt();

    if (m_nSelectedUnderlord.m_Value)
        panorama::DispatchEvent(DACEventUnderlordUpdated(), nullptr, UnderlordID_t(), m_nSelectedUnderlord);
}

// client.dll:0x10cd40 (458 B)
void CDACEventSchema::LoadActiveChallengeSlot() {
    m_nActiveChallengeSlot.m_nValue = g_dac_active_challenge_slot_id.GetInt();

    CUtlBuffer bufFile;
    if (ReadSteamRemoteStorageFile(bufFile, ACTIVE_CHALLENGE_SLOT_FILE_NAME) && bufFile.GetInt() == ACTIVE_CHALLENGE_SLOT_FILE_VERSION)
        m_nActiveChallengeSlot.m_nValue = bufFile.GetInt();

    panorama::DispatchEvent(DACActiveChallengeUpdated(), nullptr, m_nActiveChallengeSlot);
}

// client.dll:0x110800 (407 B)
void CDACEventSchema::SetActiveChallengeSlot(EventChallengeSlotID_t nSlot) {
    if (!m_pDefinition)
        return;

    if (nSlot == EventChallengeSlotID_t()) {
        StoreActiveChallengeSlot(EventChallengeSlotID_t());
        return;
    }

    const EventChallengeSlot_t* pSlot = m_pDefinition->FindChallengeSlot(nSlot);
    bool bIsObjectiveSlot = pSlot && pSlot->HasTag("ObjectiveSlot");
    if (!bIsObjectiveSlot || GetChallengeInSlot(nSlot) == EventChallengeID_t()) {
        StoreActiveChallengeSlot(EventChallengeSlotID_t());
        return;
    }
    StoreActiveChallengeSlot(nSlot);
}

// client.dll:0x1109a0 (666 B)
void CDACEventSchema::StoreActiveChallengeSlot(EventChallengeSlotID_t nSlot) {
    m_nActiveChallengeSlot = nSlot;

    CUtlBuffer bufFile;
    bufFile.PutInt(ACTIVE_CHALLENGE_SLOT_FILE_VERSION);
    bufFile.PutInt(m_nActiveChallengeSlot.m_nValue);
    g_dac_active_challenge_slot_id.SetValue(m_nActiveChallengeSlot.m_nValue);
    WriteSteamRemoteStorageFileAsync(ACTIVE_CHALLENGE_SLOT_FILE_NAME, bufFile);

    panorama::DispatchEvent(DACActiveChallengeUpdated(), nullptr, m_nActiveChallengeSlot);
}
