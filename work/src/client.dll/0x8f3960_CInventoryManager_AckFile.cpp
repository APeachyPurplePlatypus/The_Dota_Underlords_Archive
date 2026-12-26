// src: str "item_clientacks.txt" @ 0xeb1288; public Source SDK 2013 econ_item_inventory.cpp (names and statement order)
//   CInventoryManager::VerifyAckFileLoaded 0x8f3960 (263 B), CInventoryManager::SaveAckFile 0x8f3cb0 (241 B)
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/dac_inventory.h"
#include "../../include/source2/steam_remote_storage.h"
#include "../../include/source2/tier1/keyvalues.h"
#include "../../include/source2/tier1/utlbuffer.h"

#define ITEM_CLIENTACK_FILE "item_clientacks.txt"

// client.dll:0x8f3960 (263 B)
void CInventoryManager::VerifyAckFileLoaded() {
    if (m_pkvItemClientAckFile) {
        return;
    }

    m_pkvItemClientAckFile = new KeyValues(ITEM_CLIENTACK_FILE);

    ISteamRemoteStorage* pRemoteStorage = SteamRemoteStorage();
    if (pRemoteStorage) {
        if (pRemoteStorage->FileExists(ITEM_CLIENTACK_FILE)) {
            int32_t nFileSize = pRemoteStorage->GetFileSize(ITEM_CLIENTACK_FILE);
            if (nFileSize > 0) {
                CUtlBuffer buf(0, nFileSize);
                if (pRemoteStorage->FileRead(ITEM_CLIENTACK_FILE, buf.Base(), nFileSize) == nFileSize) {
                    buf.SeekPut(CUtlBuffer::SEEK_HEAD, nFileSize);
                    m_pkvItemClientAckFile->ReadAsBinary(buf);
                }
            }
        }
    }
}

// client.dll:0x8f3cb0 (241 B)
void CInventoryManager::SaveAckFile() {
    if (!m_bClientAckDirty) {
        return;
    }
    m_bClientAckDirty = false;

    ISteamRemoteStorage* pRemoteStorage = SteamClient() ? static_cast<ISteamRemoteStorage*>(SteamClient()->GetISteamGenericInterface(
        SteamAPI_GetHSteamUser(), SteamAPI_GetHSteamPipe(), STEAMREMOTESTORAGE_INTERFACE_VERSION)) : nullptr;
    if (pRemoteStorage) {
        CUtlBuffer buf;
        m_pkvItemClientAckFile->WriteAsBinary(buf);
        pRemoteStorage->FileWrite(ITEM_CLIENTACK_FILE, buf.Base(), buf.TellPut());
    }
}
