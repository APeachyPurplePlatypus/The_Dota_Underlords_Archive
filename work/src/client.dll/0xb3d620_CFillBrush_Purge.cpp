// src: str ("panorama::CFillBrush::Purge", "fillbrush.h") (client.dll:0xb3d620, 482 B)
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <stddef.h>
#include <stdint.h>

enum LoggingSeverity_t {
    LS_MESSAGE = 0,
    LS_WARNING = 1,
    LS_ASSERT = 2,
    LS_ERROR = 3,
    LS_HIGHEST_SEVERITY = 4
};
enum LoggingResponse_t { LR_CONTINUE = 0 };

struct LeafCodeInfo_t {
    const char* m_pszFileName;
    int m_nLine;
    const char* m_pszFunctionName;
    LeafCodeInfo_t(const char* f, int l, const char* fn); // src: client.dll:0x090830
};

struct MiniDumpUserStream_t {
    const void* m_pData;
    size_t m_nSize;
    MiniDumpUserStream_t(const void* pData, size_t nSize); // src: client.dll:0x090870
};

struct MiniDumpOptions_t {
    const char* m_pszPrefix;
    uint32_t m_nFlags;
    MiniDumpUserStream_t m_Stream;
    void* m_pReserved;
    MiniDumpOptions_t(const char* pszPrefix, uint32_t nFlags, const MiniDumpUserStream_t& stream); // src: client.dll:0x090840
};

class IMemAlloc {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

extern "C" {
__declspec(dllimport) extern int LOG_GENERAL;
__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);
__declspec(dllimport) bool Plat_ShouldCollectMiniDumpsForFatalErrors();
__declspec(dllimport) uint32_t GetDefaultMiniDumpTypeFlags();
__declspec(dllimport) void InvokeMiniDumpHandler(void* pExceptionInfo, const MiniDumpOptions_t& opts, bool bFull);
__declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int nCode);
}
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const LeafCodeInfo_t& code, const char* pMessageFormat, ...);

namespace panorama {

template <typename T>
struct CUtlMemorySimple {
    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    ~CUtlMemorySimple() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct CUtlVectorSimple {
    int m_Size;
    uint32_t m_Reserved04;
    CUtlMemorySimple<T> m_Memory;

    ~CUtlVectorSimple() { Purge(); }

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }
};

struct GradientStop_t {
    float m_flPosition;
    float m_flRed;
    float m_flGreen;
    float m_flBlue;
};

struct CLinearGradientData {
    float m_flStartX;                          // +0x00
    float m_flStartY;                          // +0x04
    float m_flEndX;                            // +0x08
    float m_flEndY;                            // +0x0c
    uint32_t m_nStartUnits;                    // +0x10
    uint32_t m_nEndUnits;                      // +0x14
    uint32_t m_nFlags;                         // +0x18
    uint32_t m_nSpreadMode;                    // +0x1c
    CUtlVectorSimple<GradientStop_t> m_Stops;  // +0x20
};
static_assert(sizeof(CLinearGradientData) == 0x38, "CLinearGradientData");

struct CRadialGradientData {
    float m_flCenterX;                         // +0x00
    float m_flCenterY;                         // +0x04
    float m_flOffsetX;                         // +0x08
    float m_flOffsetY;                         // +0x0c
    float m_flRadiusX;                         // +0x10
    float m_flRadiusY;                         // +0x14
    uint32_t m_nCenterUnits;                   // +0x18
    uint32_t m_nOffsetUnits;                   // +0x1c
    uint32_t m_nRadiusUnits;                   // +0x20
    uint32_t m_nShape;                         // +0x24
    uint32_t m_nExtent;                        // +0x28
    uint32_t m_nFlags;                         // +0x2c
    CUtlVectorSimple<GradientStop_t> m_Stops;  // +0x30
};
static_assert(sizeof(CRadialGradientData) == 0x48, "CRadialGradientData");

struct CBrushPatternData {
    uint64_t m_pTexture;
    uint64_t m_nWidth;
    uint64_t m_nHeight;
    uint64_t m_nFormat;
    uint64_t m_nWrapMode;
    uint64_t m_nFilterMode;
    uint64_t m_nFlags;
    uint64_t m_TransformRow0;
    uint64_t m_TransformRow1;
    uint64_t m_TransformRow2;
    uint64_t m_TransformRow3;
    uint64_t m_ColorMod0;
    uint64_t m_ColorMod1;
    uint64_t m_Bounds0;
    uint64_t m_Bounds1;
    uint64_t m_Bounds2;
    uint64_t m_Bounds3;
    uint64_t m_Bounds4;
    uint64_t m_Bounds5;
};
static_assert(sizeof(CBrushPatternData) == 0x98, "CBrushPatternData");

class CFillBrush {
public:
    void Purge();

    int m_nType;     // +0x00
    void* m_pData;   // +0x08
};

void CFillBrush::Purge() {
    switch (m_nType) {
    case 0:
        break;
    case 1:
        delete static_cast<CLinearGradientData*>(m_pData);
        m_pData = nullptr;
        break;
    case 2:
        delete static_cast<CRadialGradientData*>(m_pData);
        m_pData = nullptr;
        break;
    case 3:
        delete static_cast<CBrushPatternData*>(m_pData);
        m_pData = nullptr;
        break;
    default:
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) {
            LoggingSystem_Log(
                LOG_GENERAL,
                LS_HIGHEST_SEVERITY,
                LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\panorama\\layout\\fillbrush.h", 0x31e, "panorama::CFillBrush::Purge"),
                "Invalid type %d on fillbrush\n",
                m_nType);
        }
        if (Plat_ShouldCollectMiniDumpsForFatalErrors()) {
            MiniDumpOptions_t opts("error", GetDefaultMiniDumpTypeFlags(), MiniDumpUserStream_t(nullptr, 0));
            InvokeMiniDumpHandler(nullptr, opts, true);
        }
        Plat_ExitProcess(1);
    }

    m_nType = 0;
}

} // namespace panorama
