// src: str ("CDACCombatUniformRandomStream::Install", "CDACCombatUniformRandomStream::SetSeed",
//           "ThreadInMainThread()", "!s_pInstalledStream", "!m_bSeedInitialized", "!s_pOldGlobalRandom")
// src: imp (tier0.dll!ThreadInMainThread, tier0.dll!AssertMsg_ConditionFailed, tier0.dll!g_pMemAlloc,
//           vstdlib.dll!??0CUniformRandomStream@@QEAA@XZ, vstdlib.dll!GetDefaultUniformRandomStream,
//           vstdlib.dll!InstallUniformRandomStream)
// Target: server.dll:0x1bd4d0 (384 B)

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

struct AssertInfo_t {
    const void* m_pAnchor;
};

class IMemAlloc {
public:
    virtual ~IMemAlloc() = 0;
    virtual void* Alloc(size_t nSize) = 0;
};

extern "C" {
__declspec(dllimport) IMemAlloc* g_pMemAlloc;
__declspec(dllimport) bool __cdecl ThreadInMainThread();
__declspec(dllimport) bool __cdecl AssertMsg_ConditionFailed(
    const AssertInfo_t* pInfo, const char* pszFmt, const char* pszFunc, const char* pszExpr);
}

extern int g_AssertAnchor;

#define COMBAT_ASSERT_MSG(expr, fn)                                                                 \
    do {                                                                                            \
        if (!(expr)) {                                                                              \
            static const AssertInfo_t s_info = { &g_AssertAnchor };                                 \
            if (AssertMsg_ConditionFailed(&s_info, "Assertion Failed in function %s():\n%s", fn, #expr)) { \
                __debugbreak();                                                                     \
            }                                                                                       \
        }                                                                                           \
    } while (0)

class IUniformRandomStream {
public:
    virtual void SetSeed(int iSeed) = 0;
    virtual float RandomFloat(float flMinVal = 0.0f, float flMaxVal = 1.0f) = 0;
};

class CUniformRandomStream : public IUniformRandomStream {
public:
    __declspec(dllimport) CUniformRandomStream();
    virtual void SetSeed(int iSeed) override;
    virtual float RandomFloat(float flMinVal = 0.0f, float flMaxVal = 1.0f) override;

private:
    int m_idum;        // +0x08
    int m_iy;          // +0x0c
    int m_iv[32];      // +0x10..+0x90
    uint32_t m_nOwnerID;   // +0x90 (imported vstdlib layout, unaccessed)
    int32_t m_nLockDepth;  // +0x94
    int32_t m_nSpinCount;  // +0x98
    int32_t m_nFlags;      // +0x9c
};
static_assert(sizeof(CUniformRandomStream) == 0xa0, "CUniformRandomStream size");

extern "C" __declspec(dllimport) IUniformRandomStream* __cdecl GetDefaultUniformRandomStream();
extern "C" __declspec(dllimport) void __cdecl InstallUniformRandomStream(IUniformRandomStream* pStream);

class CDACCombatUniformRandomStream final : public IUniformRandomStream {
public:
    void* operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }
    void operator delete(void* p) {}

    CDACCombatUniformRandomStream()
        : m_nSuspendCount(0)
        , m_bSeedInitialized(false)
        , m_Stream() {}

    virtual void SetSeed(int iSeed) override {
        if (ThreadInMainThread() && m_nSuspendCount == 0) {
            COMBAT_ASSERT_MSG(!m_bSeedInitialized, "CDACCombatUniformRandomStream::SetSeed");
            m_Stream.SetSeed(iSeed);
            m_bSeedInitialized = true;
            return;
        }
        GetDefaultUniformRandomStream()->SetSeed(iSeed);
    }

    virtual float RandomFloat(float flMinVal = 0.0f, float flMaxVal = 1.0f) override;

    static void Install(int nSeed);

private:
    int32_t m_nSuspendCount;        // +0x08
    bool m_bSeedInitialized;        // +0x0c
    CUniformRandomStream m_Stream;  // +0x10..+0xb0
};
static_assert(sizeof(CDACCombatUniformRandomStream) == 0xb0, "CDACCombatUniformRandomStream size");

static CDACCombatUniformRandomStream* s_pInstalledStream;
static IUniformRandomStream* s_pOldGlobalRandom;
extern IUniformRandomStream* g_pRandom;

// server.dll:0x1bd4d0 (384 B)
void CDACCombatUniformRandomStream::Install(int nSeed) {
    COMBAT_ASSERT_MSG(ThreadInMainThread(), "CDACCombatUniformRandomStream::Install");
    const int nCombatSeed = nSeed + 123456;
    COMBAT_ASSERT_MSG(!s_pInstalledStream, "CDACCombatUniformRandomStream::Install");
    CDACCombatUniformRandomStream* pStream = new CDACCombatUniformRandomStream();
    s_pInstalledStream = pStream;
    pStream->SetSeed(nCombatSeed);
    InstallUniformRandomStream(s_pInstalledStream);
    COMBAT_ASSERT_MSG(!s_pOldGlobalRandom, "CDACCombatUniformRandomStream::Install");
    s_pOldGlobalRandom = g_pRandom;
    g_pRandom = s_pInstalledStream;
}
