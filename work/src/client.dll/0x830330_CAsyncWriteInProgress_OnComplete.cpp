// src: str "CAsyncWriteInProgress::OnComplete( \"%s\" ) -> %s at %.3f\n", "Success", "Error (%d:%d)",
//      "WriteSteamRemoteStorageFileAsync( \"%s\" ) -> at %.3f\n",
//      "WriteSteamRemoteStorageFileAsync failed due to missing ISteamRemoteStorage pointer!\n";
//      RTTI .?AV?$CCallResult@VCAsyncWriteInProgress@@URemoteStorageFileWriteAsyncComplete_t@@@@ (client.dll vtable 0xe81cf0)
//      disasm client.dll:0x830330 (256 B, CAsyncWriteInProgress::OnComplete),
//             client.dll:0x830430 (305 B, 3 chunks, WriteSteamRemoteStorageFileAsync)
#include <stddef.h>
#include <stdint.h>
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/tier1/utlbuffer.h"
#include "../../include/source2/client_steam_api_context.h"
#include "include/w209_steam_callresult.h"
#include "../../include/source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) double Plat_FloatTime();
extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);
extern "C" __declspec(dllimport) void* SteamInternal_ContextInit(void* pContextInitData);

// src: Steamworks SDK isteamremotestorage.h (vtable order)
class ISteamRemoteStorage {
public:
    virtual bool FileWrite(const char* pchFile, const void* pvData, int32_t cubData) = 0;                 // slot 0
    virtual int32_t FileRead(const char* pchFile, void* pvData, int32_t cubDataToRead) = 0;             // slot 1
    virtual SteamAPICall_t FileWriteAsync(const char* pchFile, const void* pvData, uint32_t cubData) = 0; // slot 2 (+0x10)
};

// src: Steamworks SDK STEAM_DEFINE_USER_INTERFACE_ACCESSOR (init callback client.dll:0x3145b0)
inline ISteamRemoteStorage* SteamRemoteStorage() {
    static void* s_CallbackCounterAndContext[3] = { (void*)&SteamAPI_Init_ISteamRemoteStorage, 0, 0 };
    return *(ISteamRemoteStorage**)SteamInternal_ContextInit(s_CallbackCounterAndContext);
}

enum EResult { k_EResultOK = 1 };

struct RemoteStorageFileWriteAsyncComplete_t {
    enum { k_iCallback = 1331 }; // src: CCallResult ctor stores 0x533 (client.dll:0x8304e0)
    EResult m_eResult;
};

// src: public/tier1/fmtstr.h (ctor client.dll:0x090530, Format client.dll:0x27f3f0)
template <int SIZE_BUF, bool QUIET_TRUNCATION = false>
class CFmtStrN {
public:
    CFmtStrN(const char* pszFormat, ...);
    virtual ~CFmtStrN() {}
    const char* Format(const char* pszFormat, ...);
    const char* Get() const { return m_szBuf; }

    bool m_bQuietTruncation;
    char m_szBuf[SIZE_BUF];
    int m_nLength;
};
typedef CFmtStrN<256> CFmtStr;

class CAsyncWriteInProgress {
public:
    void OnComplete(RemoteStorageFileWriteAsyncComplete_t* pResult, bool bIOFailure);

    SteamAPICall_t m_hWriteCall; // +0x00 // guess: FileWriteAsync result stored by WriteSteamRemoteStorageFileAsync
    CUtlString m_sFileName;      // +0x08 // src: str "OnComplete( \"%s\" )"
    CCallResult<CAsyncWriteInProgress, RemoteStorageFileWriteAsyncComplete_t> m_callback; // +0x10
};
static_assert(sizeof(CAsyncWriteInProgress) == 0x38, "CAsyncWriteInProgress size");

// client.dll:0x830330
void CAsyncWriteInProgress::OnComplete(RemoteStorageFileWriteAsyncComplete_t* pResult, bool bIOFailure) {
    bool bSuccess = !bIOFailure && pResult && pResult->m_eResult == k_EResultOK;
    CFmtStr strResult("Success");
    if (!bSuccess)
        strResult.Format("Error (%d:%d)", bIOFailure, pResult ? pResult->m_eResult : -1);
    Msg("CAsyncWriteInProgress::OnComplete( \"%s\" ) -> %s at %.3f\n", m_sFileName.Get(), strResult.Get(), Plat_FloatTime());
    delete this;
}

// client.dll:0x830430
void WriteSteamRemoteStorageFileAsync(const char* pszFileName, CUtlBuffer& buf) {
    ISteamRemoteStorage* pRemoteStorage = SteamRemoteStorage();
    if (!pRemoteStorage) {
        Msg("WriteSteamRemoteStorageFileAsync failed due to missing ISteamRemoteStorage pointer!\n");
        return;
    }
    Msg("WriteSteamRemoteStorageFileAsync( \"%s\" ) -> at %.3f\n", pszFileName, Plat_FloatTime());
    CAsyncWriteInProgress* pWrite = new CAsyncWriteInProgress();
    pWrite->m_hWriteCall = pRemoteStorage->FileWriteAsync(pszFileName, buf.Base(), buf.TellPut());
    pWrite->m_sFileName = pszFileName;
    pWrite->m_callback.Set(pWrite->m_hWriteCall, pWrite, &CAsyncWriteInProgress::OnComplete);
}
