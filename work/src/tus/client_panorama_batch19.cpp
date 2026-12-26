// Reconstructed Source 2 client.dll panorama/tier1/tier2 batch 19 (gem-w1, r13)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: tier0.dll!V_stricmp_fast
__declspec(dllimport) void* KeyValuesSystem();                            // src: tier0.dll!KeyValuesSystem
}

class IMemAllocB19 {
public:
    virtual void v00() = 0;
    virtual void* Alloc(size_t nSize) = 0;                 // slot 1 (+0x08)
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void Free(void* pMem) = 0;                     // slot 5 (+0x28)
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void FreeRegion(uint8_t nTag, void* pMem) = 0; // slot 10 (+0x50)
};

extern "C" __declspec(dllimport) IMemAllocB19* g_pMemAlloc; // src: tier0.dll!g_pMemAlloc

void* operator new(size_t nSize);            // src: client.dll:0x8d90d0
void operator delete(void* p, size_t nSize); // src: client.dll:0xacbeb0

class CThreadSyncObject {
public:
    __declspec(dllimport) ~CThreadSyncObject(); // src: tier0.dll!??1CThreadSyncObject@@QEAA@XZ
};

// =============================================================================
// 1. Refcounted object Release (client.dll:0xc2aeb0, 70 B)
// =============================================================================
class CRefCountedBufferObj {
public:
    uint8_t m_OpaqueHead[0x10468]; // +0x00..+0x10468 // RULE-EXCEPTION: filler-member, opaque object state before refcount
    long m_nRefCount;              // +0x10468
    uint8_t m_OpaqueTail[0x1c];    // +0x1046c..+0x10488 // RULE-EXCEPTION: filler-member, opaque tail to sizeof 0x10488

    ~CRefCountedBufferObj(); // src: client.dll:0xc26ab0

    // src: guess - atomic decrement and delete on zero (client.dll:0xc2aeb0)
    int32_t Release();
};
static_assert(offsetof(CRefCountedBufferObj, m_nRefCount) == 0x10468, "m_nRefCount");
static_assert(sizeof(CRefCountedBufferObj) == 0x10488, "CRefCountedBufferObj size");

int32_t CRefCountedBufferObj::Release() {
    if (_InterlockedDecrement(&m_nRefCount) <= 0) {
        delete this;
        return 0;
    }
    return m_nRefCount;
}

// =============================================================================
// 2. Perforce file open/add/edit dispatch (client.dll:0xc23300, 74 B)
// =============================================================================
class IP4Interface {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0;
    virtual bool SubmitOrOpenFile(const char* pPath, void* pOwner, int32_t nMode, int32_t nFlags) = 0; // slot 67 (+0x218)
};

extern IP4Interface* g_p4; // src: client.dll:0x111bcb0

struct SP4FileAction {
    void* m_pVTable;     // +0x00
    const char* m_pPath; // +0x08
    int32_t m_nMode;     // +0x10
    int32_t m_nFlags;    // +0x14

    // src: guess - forwards file operation to global p4 interface (client.dll:0xc23300)
    bool PerformOp();
};
static_assert(offsetof(SP4FileAction, m_nFlags) == 0x14, "m_nFlags");

bool SP4FileAction::PerformOp() {
    if (!g_p4) {
        return true;
    }
    const char* pPath = m_pPath ? m_pPath : "";
    return g_p4->SubmitOrOpenFile(pPath, nullptr, m_nMode, m_nFlags);
}

// =============================================================================
// 3. SP4FileDesc::IsDifferent (client.dll:0xc22e30, 125 B)
// =============================================================================
struct SP4FileDesc {
    void* m_pVTable;          // +0x00
    const char* m_pName;      // +0x08
    int32_t m_nField10;       // +0x10
    uint16_t m_nField14;      // +0x14
    uint16_t m_nReserved16;   // +0x16
    uint32_t m_nField18;      // +0x18
    uint8_t m_Opaque1C[0x28]; // +0x1c..+0x44 // RULE-EXCEPTION: filler-member, opaque descriptor state
    float m_flField44;        // +0x44
    uint8_t m_Opaque48[0x04]; // +0x48..+0x4c // RULE-EXCEPTION: filler-member, opaque descriptor state
    int32_t m_nField4C;       // +0x4c
    uint16_t m_nField50;      // +0x50

    // src: guess - compares descriptor fields case-insensitively on name (client.dll:0xc22e30)
    bool IsDifferent(const SP4FileDesc& other) const;
};
static_assert(offsetof(SP4FileDesc, m_flField44) == 0x44, "m_flField44");
static_assert(offsetof(SP4FileDesc, m_nField4C) == 0x4c, "m_nField4C");
static_assert(offsetof(SP4FileDesc, m_nField50) == 0x50, "m_nField50");

bool SP4FileDesc::IsDifferent(const SP4FileDesc& other) const {
    if (m_pName && other.m_pName && V_stricmp_fast(m_pName, other.m_pName) != 0) {
        return true;
    }
    if (m_nField10 != other.m_nField10) {
        return true;
    }
    if (m_nField14 != other.m_nField14) {
        return true;
    }
    if (m_nField50 != other.m_nField50) {
        return true;
    }
    if (m_nField4C != other.m_nField4C) {
        return true;
    }
    if (m_nField18 != other.m_nField18) {
        return true;
    }
    if (m_flField44 != other.m_flField44) {
        return true;
    }
    return false;
}

// =============================================================================
// 4-6. Blend payload helpers (client.dll:0xc25980, 0xc259e0, 0xc25a50)
// =============================================================================
extern bool AlmostEqualFloat(float a, float b, float eps); // src: client.dll:0x249570

struct SSeqProvider {
    uint8_t m_OpaqueHead[0x54]; // +0x00..+0x54 // RULE-EXCEPTION: filler-member, opaque provider state
    uint32_t m_nSeq;            // +0x54
};
extern SSeqProvider* g_pBlendSeqA; // src: client.dll:0x112e228
extern SSeqProvider* g_pBlendSeqB; // src: client.dll:0x112e198

struct SBlendSub00 {
    float m_v0[4];   // +0x00
    float m_v1;      // +0x10
    uint32_t m_nSeq; // +0x14

    void Init(float flVal);                                                                  // src: client.dll:0xae41b0
    bool IsDifferent(const SBlendSub00& other) const;                                        // src: client.dll:0xae41d0
    static void Lerp(SBlendSub00* pOut, float t, const SBlendSub00* pA, const SBlendSub00* pB); // src: client.dll:0xae4270
};
static_assert(sizeof(SBlendSub00) == 0x18, "SBlendSub00 size");

struct SBlendSub18 {
    uint32_t m_Words[12]; // +0x00..+0x30
    uint8_t m_bFlag;      // +0x30
    uint32_t m_nSeq;      // +0x34

    void Init(float flVal);                                                                  // src: client.dll:0xc651f0
    bool IsDifferent(const SBlendSub18& other) const;                                        // src: client.dll:0xc65240
    static void Lerp(SBlendSub18* pOut, float t, const SBlendSub18* pA, const SBlendSub18* pB); // src: client.dll:0xc65330
};
static_assert(sizeof(SBlendSub18) == 0x38, "SBlendSub18 size");

struct SBlendPayload {
    SBlendSub00 m_Sub00; // +0x00
    SBlendSub18 m_Sub18; // +0x18
    float m_flAlpha;     // +0x50

    // src: guess - initializes both sub-payloads with 5.0f and copies sequence tags (client.dll:0xc25980)
    SBlendPayload();

    // src: guess - compares sub-payloads and alpha within 0.01f (client.dll:0xc259e0)
    bool Equals(const SBlendPayload& other) const;

    // src: guess - linearly interpolates both sub-payloads and alpha (client.dll:0xc25a50)
    static void Lerp(SBlendPayload* pOut, const SBlendPayload* pFrom, const SBlendPayload* pTo, float t);
};
static_assert(sizeof(SBlendPayload) == 0x54, "SBlendPayload size");

SBlendPayload::SBlendPayload() {
    m_Sub00.Init(5.0f);
    m_Sub18.Init(5.0f);
    m_flAlpha = -1.0f;
    m_Sub00.m_nSeq = g_pBlendSeqA->m_nSeq;
    m_Sub18.m_nSeq = g_pBlendSeqB->m_nSeq;
}

bool SBlendPayload::Equals(const SBlendPayload& other) const {
    if (&other == this) {
        return true;
    }
    if (m_Sub00.IsDifferent(other.m_Sub00)) {
        return false;
    }
    if (m_Sub18.IsDifferent(other.m_Sub18)) {
        return false;
    }
    if (!AlmostEqualFloat(m_flAlpha, other.m_flAlpha, 0.01f)) {
        return false;
    }
    return true;
}

void SBlendPayload::Lerp(SBlendPayload* pOut, const SBlendPayload* pFrom, const SBlendPayload* pTo, float t) {
    SBlendSub00::Lerp(&pOut->m_Sub00, t, &pFrom->m_Sub00, &pTo->m_Sub00);
    SBlendSub18::Lerp(&pOut->m_Sub18, t, &pFrom->m_Sub18, &pTo->m_Sub18);
    pOut->m_flAlpha = pFrom->m_flAlpha + (pTo->m_flAlpha - pFrom->m_flAlpha) * t;
}

// =============================================================================
// 7. KeyValues pool-scoped create helper (client.dll:0xc01610, 200 B)
// =============================================================================
class IKeyValuesSystemB19 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void* CreatePool() = 0;                // slot 16 (+0x80)
    virtual void v17() = 0;
    virtual void* SetCurrentPool(void* pPool) = 0; // slot 18 (+0x90)
};

struct SKVEntryBuilder {
    void* InitNode(); // src: client.dll:0xc00690
};

struct SKVNode {
    void LoadFrom(const char* pName, int32_t nFlags); // src: client.dll:0xc00a70
};

struct SKVPoolHolder {
    void* m_pNode; // +0x00
    void* m_pPool; // +0x08

    SKVPoolHolder() : m_pNode(nullptr), m_pPool(nullptr) {}
};

// src: guess - allocates node inside fresh KeyValuesSystem pool (client.dll:0xc01610)
SKVPoolHolder* CreateKVInNewPool(SKVEntryBuilder* pBuilder, const char* pName, int32_t nFlags) {
    SKVPoolHolder* pHolder = new SKVPoolHolder();
    IKeyValuesSystemB19* pKV1 = static_cast<IKeyValuesSystemB19*>(KeyValuesSystem());
    pHolder->m_pPool = pKV1->CreatePool();
    IKeyValuesSystemB19* pKV2 = static_cast<IKeyValuesSystemB19*>(KeyValuesSystem());
    void* pPrevPool = pKV2->SetCurrentPool(pHolder->m_pPool);
    SKVNode* pNode = static_cast<SKVNode*>(pBuilder->InitNode());
    pNode->LoadFrom(pName, nFlags);
    IKeyValuesSystemB19* pKV3 = static_cast<IKeyValuesSystemB19*>(KeyValuesSystem());
    pKV3->SetCurrentPool(pPrevPool);
    pHolder->m_pNode = pNode;
    return pHolder;
}

// =============================================================================
// 8. KeyValues/JSON file loader ctor (client.dll:0xbe4a90, 241 B)
// =============================================================================
class CUtlBufferB19 {
public:
    void* m_pMemory;        // +0x00
    int32_t m_nAllocCount;  // +0x08
    int32_t m_nGrowSize;    // +0x0c
    uint8_t m_Opaque[0x30]; // +0x10..+0x40 // RULE-EXCEPTION: filler-member, opaque CUtlBuffer tail

    CUtlBufferB19(int32_t nGrowSize, int32_t nInitSize, int32_t nFlags); // src: client.dll:0xc10180
    ~CUtlBufferB19() {
        if ((m_nGrowSize & 0xc0000000) == 0 && m_pMemory) {
            g_pMemAlloc->Free(m_pMemory);
        }
    }
};
static_assert(sizeof(CUtlBufferB19) == 0x40, "CUtlBufferB19 size");

class IFileSystemReadB19 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0;
    virtual bool ReadFile(const char* pFileName, const char* pPathID, CUtlBufferB19& buf, int32_t nMaxBytes, int32_t nStartingByte, void* pfnAlloc) = 0; // slot 14 (+0x70)
};

class CFullFileSystemBase {
public:
    virtual ~CFullFileSystemBase() = 0;
};

class CFullFileSystemHolder : public CFullFileSystemBase, public IFileSystemReadB19 {};
extern CFullFileSystemHolder* g_pFullFileSystem; // src: client.dll:0x111bc20
extern uint8_t g_KVParseContext;                 // src: client.dll:0x10a88d0

struct SKVParseInner {
    SKVParseInner(); // src: client.dll:0xaa80e0
    bool ParseFromBuffer(void* pOwner, CUtlBufferB19* pBuf, void* pCtx, const char* pFileName); // src: client.dll:0xaad660
};

class CKVFileLoader {
public:
    void* m_pError;            // +0x00
    SKVParseInner m_Inner;     // +0x08
    uint8_t m_Opaque09[0x62f]; // +0x09..+0x638 // RULE-EXCEPTION: filler-member, opaque parser body
    bool m_bLoaded;            // +0x638

    void SetError(const char* pMsg); // src: client.dll:0xbf6df0

    // src: guess - reads file into text CUtlBuffer and parses contents (client.dll:0xbe4a90)
    explicit CKVFileLoader(const char* pFileName);
};
static_assert(offsetof(CKVFileLoader, m_bLoaded) == 0x638, "m_bLoaded");

CKVFileLoader::CKVFileLoader(const char* pFileName)
    : m_pError(nullptr)
    , m_Inner()
    , m_bLoaded(false) {
    CUtlBufferB19 buf(0, 0, 1);
    m_bLoaded = g_pFullFileSystem->ReadFile(pFileName, nullptr, buf, 0, 0, nullptr);
    if (m_bLoaded) {
        if (!m_Inner.ParseFromBuffer(this, &buf, &g_KVParseContext, pFileName)) {
            m_bLoaded = false;
        }
    } else {
        SetError("Failed to open file");
    }
}

// =============================================================================
// 9. CBaseFile::MustRead (client.dll:0xc2a960, 238 B)
// =============================================================================
enum LoggingSeverity_t { LS_HIGHEST_SEVERITY = 4 };
enum LoggingResponse_t { LR_CONTINUE = 0 };

struct LeafCodeInfo_t {
    const char* m_pszFileName;
    int32_t m_nLine;
    const char* m_pszFunctionName;
    LeafCodeInfo_t(const char* pszFileName, int32_t nLine, const char* pszFunctionName); // src: client.dll:0x090830
};

struct SMiniDumpUserStreamB19 {
    const void* m_pData;
    size_t m_nSize;
    SMiniDumpUserStreamB19(const void* pData, size_t nSize); // src: client.dll:0x090870
};

struct SMiniDumpOptionsB19 {
    const char* m_pszPrefix;
    uint32_t m_nFlags;
    SMiniDumpUserStreamB19 m_Stream;
    void* m_pReserved;
    SMiniDumpOptionsB19(const char* pszPrefix, uint32_t nFlags, const SMiniDumpUserStreamB19& stream); // src: client.dll:0x090840
};

extern "C" {
__declspec(dllimport) extern int32_t LOG_GENERAL;
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int32_t channelID, LoggingSeverity_t severity);
__declspec(dllimport) bool Plat_ShouldCollectMiniDumpsForFatalErrors();
__declspec(dllimport) uint32_t GetDefaultMiniDumpTypeFlags();
__declspec(dllimport) void InvokeMiniDumpHandler(void* pExceptionInfo, const SMiniDumpOptionsB19& opts, bool bFull);
__declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int32_t nCode);
}
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int32_t channelID, LoggingSeverity_t severity, const LeafCodeInfo_t& code, const char* pFmt, ...);

class IFileSystemMustReadB19 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0;
    virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0;
    virtual void v144() = 0; virtual void v145() = 0; virtual void v146() = 0;
    virtual void Flush(void* pFile, int32_t nMode) = 0; // slot 147 (+0x498)
};

class CBaseFileSystemMustReadB19 {
public:
    virtual int32_t Read(void* pOutput, int32_t nSize, void* pFile) { return 0; } // slot 0 (+0x00)
};

class CFullFSMustReadB19 : public IFileSystemMustReadB19 {
public:
    CBaseFileSystemMustReadB19 m_Base; // +0x08
};
extern CFullFSMustReadB19* g_pFullFileSystemMR; // src: client.dll:0x111bc20

struct CBaseFileB19 {
    void* m_pHandle; // +0x00

    // src: str "CBaseFile::MustRead" (client.dll:0xc2a960)
    void MustRead(void* pBuf, int32_t nSize);
};

void CBaseFileB19::MustRead(void* pBuf, int32_t nSize) {
    int32_t nRead = g_pFullFileSystemMR->m_Base.Read(pBuf, nSize, m_pHandle);
    if (nRead != nSize) {
        g_pFullFileSystemMR->Flush(nullptr, 0);
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) {
            LoggingSystem_Log(LOG_GENERAL, LS_HIGHEST_SEVERITY,
                LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier2\\fileutils.h", 0xfd, "CBaseFile::MustRead"),
                "Failed to read %d bytes\n", nSize);
        }
        if (Plat_ShouldCollectMiniDumpsForFatalErrors()) {
            SMiniDumpOptionsB19 opts("error", GetDefaultMiniDumpTypeFlags(), SMiniDumpUserStreamB19(nullptr, 0));
            InvokeMiniDumpHandler(nullptr, opts, true);
        }
        Plat_ExitProcess(1);
    }
}

namespace panorama {

struct SPanoramaSym64B19 {
    uint32_t m_nLo;
    uint32_t m_nHi;

    bool operator==(const SPanoramaSym64B19& other) const {
        return m_nLo == other.m_nLo && m_nHi == other.m_nHi;
    }
    bool operator!=(const SPanoramaSym64B19& other) const {
        return !(*this == other);
    }
};
extern SPanoramaSym64B19 g_InvalidPanelSymB19; // src: client.dll:0x1052a50
extern uint16_t g_EventSymA_B19;               // src: client.dll:0x104dcb8
extern uint16_t g_EventSymB_B19;               // src: client.dll:0x104dcbc

class IPanelInnerTextB19 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0;
    virtual const char* GetText() = 0; // slot 9 (+0x48)
};

class IPanelWrapperB19 {
public:
    void* m_pVTable;              // +0x00
    IPanelInnerTextB19* m_pInner; // +0x08
};

class IPanelHandleObjB19 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0;
    virtual IPanelWrapperB19* GetPanel() = 0; // slot 7 (+0x38)
};

class IEventMgrB19 {
public:
    virtual void v00() = 0;
    virtual void RemoveItem(void* pItem) = 0; // slot 1 (+0x08)
};

class IGlobalQueueB19 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void RemoveItem(void* pItem) = 0; // slot 9 (+0x48)
    virtual void v10() = 0;
    virtual void FlushQueue() = 0;            // slot 11 (+0x58)
};

struct SPanoramaEventDelegateB19 {
    void* m_pThis;
    void* m_pfn;
};

class IUIEngineB19 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0;
    virtual IGlobalQueueB19* GetQueue() = 0;                                                           // slot 21 (+0xa8)
    virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0;
    virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual SPanoramaSym64B19* MakeSymbol(SPanoramaSym64B19* pOut, const char* pName) = 0;             // slot 34 (+0x110)
    virtual IPanelHandleObjB19* LookupPanel(SPanoramaSym64B19* pSym) = 0;                              // slot 35 (+0x118)
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0;
    virtual void UnregisterEventHandler(const uint16_t& sym, const SPanoramaEventDelegateB19& del) = 0; // slot 46 (+0x170)
};
extern IUIEngineB19* g_pUIEngineB19; // src: client.dll:0x1121670

// =============================================================================
// 10. Panorama panel symbol match check (client.dll:0xba8b70, 248 B)
// =============================================================================
class CPanelMatchCheckB19 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void OnTextMatchChanged(bool bMatched) = 0; // slot 68 (+0x220)

    uint8_t m_Opaque08[0x18]; // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque panel state
    const char* m_pExpected;  // +0x20
    const char* m_pFilter;    // +0x28
    bool m_bFlag30;           // +0x30

    bool CheckInner(const char* pFilter, IPanelWrapperB19* pPanel, void* pArg, bool bFlag); // src: client.dll:0xaffb80

    // src: guess - resolves panel symbol and notifies text match state (client.dll:0xba8b70)
    bool OnPanelEvent(SPanoramaSym64B19* pSym, void* pArg);
};
static_assert(offsetof(CPanelMatchCheckB19, m_pExpected) == 0x20, "m_pExpected");
static_assert(offsetof(CPanelMatchCheckB19, m_pFilter) == 0x28, "m_pFilter");
static_assert(offsetof(CPanelMatchCheckB19, m_bFlag30) == 0x30, "m_bFlag30");

static inline IPanelWrapperB19* ResolvePanelBySym(SPanoramaSym64B19* pSym) {
    if (*pSym != g_InvalidPanelSymB19 && g_pUIEngineB19) {
        IPanelHandleObjB19* pObj = g_pUIEngineB19->LookupPanel(pSym);
        if (!pObj) {
            *pSym = g_InvalidPanelSymB19;
            return nullptr;
        }
        return pObj->GetPanel();
    }
    return nullptr;
}

bool CPanelMatchCheckB19::OnPanelEvent(SPanoramaSym64B19* pSym, void* pArg) {
    IPanelWrapperB19* pPanel = ResolvePanelBySym(pSym);
    const char* pFilter = m_pFilter ? m_pFilter : "";
    if (CheckInner(pFilter, pPanel, pArg, m_bFlag30)) {
        const char* pText = pPanel ? pPanel->m_pInner->GetText() : "";
        const char* pExpected = m_pExpected ? m_pExpected : "";
        OnTextMatchChanged(strcmp(pText, pExpected) == 0);
    }
    return false;
}

// =============================================================================
// 11. CVideoPlayerAudioRenderer dtor (client.dll:0xbb1460, 246 B)
// =============================================================================
// src: RTTI (.?AVCVideoPlayerAudioRenderer@panorama@@)
class CVideoPlayerAudioRenderer {
public:
    virtual ~CVideoPlayerAudioRenderer(); // client.dll:0xbb1460

    uint8_t m_Opaque08[0x08];    // +0x08..+0x10 // RULE-EXCEPTION: filler-member, alignment/pad
    CThreadSyncObject m_SyncObj; // +0x10
    uint8_t m_Opaque18[0x08];    // +0x18..+0x20 // RULE-EXCEPTION: filler-member, opaque sync tail
    IEventMgrB19* m_pMgr;        // +0x20
    void* m_pItem;               // +0x28

    void OnEventA(); // src: client.dll:0xbb2520
    void OnEventB(); // src: client.dll:0xbb2490
};
static_assert(offsetof(CVideoPlayerAudioRenderer, m_SyncObj) == 0x10, "m_SyncObj");
static_assert(offsetof(CVideoPlayerAudioRenderer, m_pMgr) == 0x20, "m_pMgr");
static_assert(offsetof(CVideoPlayerAudioRenderer, m_pItem) == 0x28, "m_pItem");

CVideoPlayerAudioRenderer::~CVideoPlayerAudioRenderer() {
    if (g_pUIEngineB19) {
        SPanoramaEventDelegateB19 delA;
        delA.m_pThis = this;
        void (CVideoPlayerAudioRenderer::*pfnA)() = &CVideoPlayerAudioRenderer::OnEventA;
        delA.m_pfn = *reinterpret_cast<void**>(&pfnA);
        uint16_t symA = g_EventSymA_B19;
        g_pUIEngineB19->UnregisterEventHandler(symA, delA);
    }
    if (g_pUIEngineB19) {
        SPanoramaEventDelegateB19 delB;
        delB.m_pThis = this;
        void (CVideoPlayerAudioRenderer::*pfnB)() = &CVideoPlayerAudioRenderer::OnEventB;
        delB.m_pfn = *reinterpret_cast<void**>(&pfnB);
        uint16_t symB = g_EventSymB_B19;
        g_pUIEngineB19->UnregisterEventHandler(symB, delB);
    }
    if (m_pItem) {
        g_pUIEngineB19->GetQueue()->FlushQueue();
        if (m_pMgr) {
            m_pMgr->RemoveItem(m_pItem);
        } else {
            g_pUIEngineB19->GetQueue()->RemoveItem(m_pItem);
        }
        m_pItem = nullptr;
    }
}

} // namespace panorama
