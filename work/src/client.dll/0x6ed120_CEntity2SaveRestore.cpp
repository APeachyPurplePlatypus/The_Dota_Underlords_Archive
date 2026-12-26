// src: RTTI (.?AVCEntity2SaveRestore@@, mirrored virtual methods in client.dll & server.dll)
// Reconstructed Source 2 CEntity2SaveRestore methods:
//   HasSaveGame (0x6f3300, 20 B), SaveGame_ForgetLastSave (0x6f3850, 85 B), GetSaveElapsedTime (0x6f3780, 89 B),
//   GetThreadDebugPrefix (0x6ed120, 165 B), Shutdown (0x6f2770, 144 B 3-chunk CHAININFO),
//   and StartNewRestore (0x6f3b20, 175 B 3-chunk CHAININFO).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#include <stddef.h>
#include <stdint.h>

enum LoggingSeverity_t {
    LS_MESSAGE = 0,
    LS_DETAILED = 1,
};

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannelID, LoggingSeverity_t severity);
extern "C" __declspec(dllimport) int LoggingSystem_Log(int nChannelID, LoggingSeverity_t severity, const char* pszFormat, ...);
extern "C" __declspec(dllimport) bool ThreadInMainThread();
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

extern int LOG_SAVE_RESTORE; // src: client.dll:0x11617e8

struct CUtlString {
    char* m_pString;

    CUtlString() : m_pString(nullptr) {}
    ~CUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Purge();                       // src: client.dll:0xaf4d00
    void Clear();                       // src: client.dll:0xbf6cc0
    void Format(const char* pFmt, ...); // src: client.dll:0xbf6df0
};

struct CFmtStrN256 {
    uint8_t m_Header[9];
    char m_szBuf[256];

    CFmtStrN256(const char* pszFormat, ...); // src: client.dll:0x090530
};

struct CSaveTimerConVar {
    void* m_pVtable;
    void* m_pField08;
    float m_flValue;          // +0x10
    int32_t m_nField14;
    void* m_pField18;
    void* m_pField20;
    void (*m_pfnInit)(int);   // +0x28
    bool m_bInitialized;      // +0x30
    bool m_bOverride;         // +0x31
};
static_assert(offsetof(CSaveTimerConVar, m_flValue) == 0x10, "m_flValue offset");
static_assert(offsetof(CSaveTimerConVar, m_pfnInit) == 0x28, "m_pfnInit offset");
static_assert(offsetof(CSaveTimerConVar, m_bInitialized) == 0x30, "m_bInitialized offset");
static_assert(offsetof(CSaveTimerConVar, m_bOverride) == 0x31, "m_bOverride offset");

extern CSaveTimerConVar* g_pSaveTimerConVar; // src: client.dll:0x105fa28

static inline float ReadSaveTimerValue() {
    CSaveTimerConVar* pVar = g_pSaveTimerConVar;
    if (!pVar) {
        return 0.0f;
    }
    if (!pVar->m_bOverride && !pVar->m_bInitialized && pVar->m_pfnInit) {
        pVar->m_pfnInit(1);
    }
    return pVar->m_flValue;
}

extern void* GetActiveSaveGame(); // src: client.dll:0x2b8770

struct SaveHistoryEntry_t {
    CUtlString m_strName;   // +0x00
    CUtlString m_strMap;    // +0x08
    uint64_t m_nField10;    // +0x10
    uint64_t m_nField18;    // +0x18
    uint64_t m_nField20;    // +0x20
    uint64_t m_nField28;    // +0x28
};
static_assert(sizeof(SaveHistoryEntry_t) == 0x30, "SaveHistoryEntry_t size");

struct SaveHistoryMutex_t {
    void* m_pDebugInfo;
    int32_t m_LockCount;
    int32_t m_RecursionCount;
    void* m_OwningThread;
    void* m_LockSemaphore;
    uintptr_t m_SpinCount;
    uint64_t m_nHistoryEpoch;
    void ResetHeader(); // src: client.dll:0x71ed40
};
static_assert(sizeof(SaveHistoryMutex_t) == 0x30, "SaveHistoryMutex_t size");

struct SaveHistoryList_t {
    void* m_pField00;
    void* m_pField08;
    void* m_pField10;
    SaveHistoryMutex_t m_Mutex;       // +0x18
    int32_t m_nCount;                 // +0x48
    int32_t m_nAlloc;                 // +0x4c
    SaveHistoryEntry_t m_Entries[16]; // +0x50

    ~SaveHistoryList_t(); // src: client.dll:0x6eca40
};
static_assert(offsetof(SaveHistoryList_t, m_nCount) == 0x48, "m_nCount offset");
static_assert(offsetof(SaveHistoryList_t, m_Entries) == 0x50, "m_Entries offset");
static_assert(sizeof(SaveHistoryList_t) == 0x350, "SaveHistoryList_t size");

struct CEntity2SaveData : public SaveHistoryList_t {
    void* m_pTail;
};
static_assert(sizeof(CEntity2SaveData) == 0x358, "CEntity2SaveData size");

class IEngineSaveRestoreHost {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void SetSaveData(void* pData); // slot 12 (+0x60)
};
extern IEngineSaveRestoreHost* g_pEngineSaveRestoreHost; // src: client.dll:0x118d698

extern void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

class CEntity2SaveRestore {
public:
    virtual ~CEntity2SaveRestore();
    void* m_pField08;
    void* m_pField10;
    void* m_pField18;
    void* m_pField20;
    void* m_pField28;
    void* m_pField30;
    void* m_pField38;
    void* m_pField40;
    void* m_pField48;
    void* m_pField50;
    void* m_pField58;
    CUtlString m_strCurrentSaveName; // +0x60
    uint32_t m_nElapsedSeconds;      // +0x68
    uint32_t m_nSaveFlags;           // +0x6c
    CUtlString m_strLastMapName;     // +0x70
    int32_t m_nSaveStartTime;        // +0x78
    int32_t m_nField7c;              // +0x7c
    bool m_bField80;                 // +0x80
    bool m_bAsyncSave;               // +0x81
    void* m_pField88;                // +0x88
    void* m_pField90;                // +0x90
    void* m_pActiveSaveContext;      // +0x98
    void* m_pFieldA0;
    void* m_pFieldA8;
    CUtlString m_strSaveSubDir;      // +0xb0
    void* m_pFieldB8;
    void* m_pFieldC0;
    void* m_pFieldC8;
    CEntity2SaveData* m_pSaveData;   // +0xd0
    bool m_bOwnsSaveData;            // +0xd8

    void FlushPendingAsyncSave();    // src: client.dll:0x6ed1d0

    // client.dll:0x6f3300 (20 B)
    virtual bool HasSaveGame() {
        return GetActiveSaveGame() != nullptr;
    }

    // client.dll:0x6f3850 (85 B)
    virtual void SaveGame_ForgetLastSave() {
        if (LoggingSystem_IsChannelEnabled(LOG_SAVE_RESTORE, LS_DETAILED)) {
            LoggingSystem_Log(LOG_SAVE_RESTORE, LS_DETAILED, "SaveGame_ForgetLastSave (clearing '%s')\n", m_strCurrentSaveName.Get());
        }
        m_strCurrentSaveName.Clear();
    }

    // client.dll:0x6f3780 (89 B)
    virtual int GetSaveElapsedTime() {
        int nDiff = static_cast<int>(ReadSaveTimerValue()) - m_nSaveStartTime;
        return nDiff >= 0 ? nDiff : 0;
    }

    // client.dll:0x6ed120 (165 B)
    virtual CUtlString GetThreadDebugPrefix() {
        CUtlString str;
        bool bMain = ThreadInMainThread();
        uint32_t tid = GetCurrentThreadId();
        if (bMain) {
            str.Format("%-15.15s[ %s ]", "MainThread", m_bAsyncSave ? "AsyncSave" : "         ");
        } else {
            str.Format("%-15.15s[ %s ]", CFmtStrN256("Async%llu", tid).m_szBuf,
                       m_bAsyncSave ? "AsyncSave" : "         ");
        }
        return str;
    }

    // client.dll:0x6f2770 (45+74+25 = 144 B 3-chunk CHAININFO)
    virtual void Shutdown() {
        FlushPendingAsyncSave();
        m_pActiveSaveContext = nullptr;
        if (m_bOwnsSaveData) {
            g_pEngineSaveRestoreHost->SetSaveData(nullptr);
            delete m_pSaveData;
        }
        m_pSaveData = nullptr;
        m_bOwnsSaveData = false;
    }

    // client.dll:0x6f3b20 (83+74+18 = 175 B 3-chunk CHAININFO)
    virtual void StartNewRestore() {
        CEntity2SaveData* pData = m_pSaveData;
        if (LoggingSystem_IsChannelEnabled(LOG_SAVE_RESTORE, LS_MESSAGE)) {
            LoggingSystem_Log(LOG_SAVE_RESTORE, LS_MESSAGE, "%s:  StartNewRestore\n", "CL");
        }
        pData->m_Mutex.ResetHeader();
        for (int i = pData->m_nCount - 1; i >= 0; --i) {
            pData->m_Entries[i].m_strMap.~CUtlString();
            pData->m_Entries[i].m_strName.~CUtlString();
        }
        pData->m_nCount = 0;
    }
};
static_assert(offsetof(CEntity2SaveRestore, m_strCurrentSaveName) == 0x60, "m_strCurrentSaveName offset");
static_assert(offsetof(CEntity2SaveRestore, m_nSaveStartTime) == 0x78, "m_nSaveStartTime offset");
static_assert(offsetof(CEntity2SaveRestore, m_bAsyncSave) == 0x81, "m_bAsyncSave offset");
static_assert(offsetof(CEntity2SaveRestore, m_pActiveSaveContext) == 0x98, "m_pActiveSaveContext offset");
static_assert(offsetof(CEntity2SaveRestore, m_pSaveData) == 0xd0, "m_pSaveData offset");
static_assert(offsetof(CEntity2SaveRestore, m_bOwnsSaveData) == 0xd8, "m_bOwnsSaveData offset");

CEntity2SaveRestore* CreateEntity2SaveRestore() {
    return new CEntity2SaveRestore();
}
