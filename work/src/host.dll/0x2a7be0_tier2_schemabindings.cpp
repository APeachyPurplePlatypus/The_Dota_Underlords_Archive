// src: Source 2 tier2/schemabindings.cpp CSchemaRegistration::RegisterAllModuleData (verified via host.dll:0x2a7be0, server.dll & client.dll 3-DLL mirrors, and str "C:\\buildworker\\dac_rel_win64\\build\\src\\tier2\\schemabindings.cpp")

#include <stddef.h>
#include <stdint.h>

class CBufferString {
public:
    CBufferString() : m_nLength(0), m_nAllocatedSize(0xC0000008u), m_pString(nullptr) {}
    ~CBufferString() { Purge(0); }

    int Length() const { return m_nLength & 0x3FFFFFFF; }

    void Clear() {
        if ((m_nAllocatedSize & 0x3FFFFFFFu) > 0u) {
            char* p = (m_nAllocatedSize & 0x40000000u) ? m_szString : m_pString;
            *p = '\0';
        }
        m_nLength &= 0xC0000000;
    }

    const char* Get() const {
        if (m_nAllocatedSize & 0x40000000u) {
            return m_szString;
        }
        return ((m_nAllocatedSize & 0x3FFFFFFFu) > 0u) ? m_pString : "";
    }

    __declspec(dllimport) const char* Insert(int nIndex, const char* pBuf, int nCount = -1, bool bIgnoreAlignment = false);
    __declspec(dllimport) void Purge(int nAllocatedBytesToPreserve = 0);

    int m_nLength;
    unsigned int m_nAllocatedSize;
    union {
        char* m_pString;
        char m_szString[8];
    };
};

static_assert(sizeof(CBufferString) == 0x10, "CBufferString size");
static_assert(offsetof(CBufferString, m_nAllocatedSize) == 4, "m_nAllocatedSize offset");
static_assert(offsetof(CBufferString, m_pString) == 8, "m_pString offset");

struct LeafCodeInfo_t {
    const char* m_pszFile;
    int m_nLine;
    const char* m_pszFunction;
    LeafCodeInfo_t(const char* f, int l, const char* fn);
};

struct MiniDumpContext_t {
    void* m_p0;
    void* m_p1;
    void* m_p2;
    MiniDumpContext_t(void* a, void* b);
};

struct MiniDumpInfo_t {
    const char* m_pszPrefix;
    unsigned int m_nFlags;
    const MiniDumpContext_t* m_pContext;
    void* m_pReserved0;
    void* m_pReserved1;
    MiniDumpInfo_t(const char* prefix, unsigned int flags, const MiniDumpContext_t& ctx);
};

static_assert(sizeof(MiniDumpContext_t) == 0x18, "MiniDumpContext_t size");
static_assert(sizeof(MiniDumpInfo_t) == 0x28, "MiniDumpInfo_t size");

enum LoggingSeverity_t { LS_FATAL = 4 };
enum LoggingResponse_t { LR_CONTINUE = 0 };

extern "C" {
__declspec(dllimport) extern int LOG_GENERAL;
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channel, int severity);
__declspec(dllimport) bool Plat_ShouldCollectMiniDumpsForFatalErrors();
__declspec(dllimport) unsigned int GetDefaultMiniDumpTypeFlags();
__declspec(dllimport) void InvokeMiniDumpHandler(void* pExceptionInfo, const MiniDumpInfo_t* pInfo, bool bForce);
__declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int nCode);
}
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channel, LoggingSeverity_t severity, const LeafCodeInfo_t& code, const char* pFormat, ...);

class ISchemaSystem {
public:
    // src: vtable slots 0-26 (unnamed in RTTI), slot 27 OnModuleRegistered
    virtual void Unk_0() = 0; virtual void Unk_1() = 0; virtual void Unk_2() = 0; virtual void Unk_3() = 0;
    virtual void Unk_4() = 0; virtual void Unk_5() = 0; virtual void Unk_6() = 0; virtual void Unk_7() = 0;
    virtual void Unk_8() = 0; virtual void Unk_9() = 0; virtual void Unk_10() = 0; virtual void Unk_11() = 0;
    virtual void Unk_12() = 0; virtual void Unk_13() = 0; virtual void Unk_14() = 0; virtual void Unk_15() = 0;
    virtual void Unk_16() = 0; virtual void Unk_17() = 0; virtual void Unk_18() = 0; virtual void Unk_19() = 0;
    virtual void Unk_20() = 0; virtual void Unk_21() = 0; virtual void Unk_22() = 0; virtual void Unk_23() = 0;
    virtual void Unk_24() = 0; virtual void Unk_25() = 0; virtual void Unk_26() = 0;
    virtual void OnModuleRegistered(const char* pModuleName) = 0; // +0xd8 (slot 27)
};

extern const char* GetSchemaModuleName();

class CSchemaRegistration {
public:
    virtual bool RegisterModuleData(ISchemaSystem* pSchemaSystem, int nPass, CBufferString* pError) = 0;
    static void RegisterAllModuleData(ISchemaSystem* pSchemaSystem);

    CSchemaRegistration* m_pNext;
    static CSchemaRegistration* s_pHead;
};

static_assert(offsetof(CSchemaRegistration, m_pNext) == 8, "CSchemaRegistration::m_pNext offset");

CSchemaRegistration* CSchemaRegistration::s_pHead = nullptr;

// host.dll:0x2a7be0 (549 B), server.dll & client.dll 3-DLL mirrors
void CSchemaRegistration::RegisterAllModuleData(ISchemaSystem* pSchemaSystem) {
    CBufferString errorBuf;
    for (int nPass = 0; nPass < 4; ++nPass) {
        int nTriesLeft = 999;
        while (nTriesLeft > 0) {
            bool bAllSucceeded = true;
            for (CSchemaRegistration* pCur = s_pHead; pCur != nullptr; pCur = pCur->m_pNext) {
                if (!pCur->RegisterModuleData(pSchemaSystem, nPass, (nTriesLeft == 1) ? &errorBuf : nullptr)) {
                    bAllSucceeded = false;
                }
            }
            if (bAllSucceeded) {
                break;
            }
            --nTriesLeft;
        }
        if (nTriesLeft <= 0) {
            if (errorBuf.Length() == 0) {
                errorBuf.Clear();
                errorBuf.Insert(0, "<no failure reason set>", -1, false);
            }
            if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_FATAL)) {
                LoggingSystem_Log(
                    LOG_GENERAL,
                    LS_FATAL,
                    LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\tier2\\schemabindings.cpp", 0x35, "CSchemaRegistration::RegisterAllModuleData"),
                    "Failed to register schema module data: %s",
                    errorBuf.Get());
            }
            if (Plat_ShouldCollectMiniDumpsForFatalErrors()) {
                MiniDumpInfo_t dumpInfo("error", GetDefaultMiniDumpTypeFlags(), MiniDumpContext_t(nullptr, nullptr));
                InvokeMiniDumpHandler(nullptr, &dumpInfo, true);
            }
            Plat_ExitProcess(1);
        }
    }
    pSchemaSystem->OnModuleRegistered(GetSchemaModuleName());
}
