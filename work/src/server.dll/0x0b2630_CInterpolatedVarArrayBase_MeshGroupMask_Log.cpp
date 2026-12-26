// src: RTTI (.?AV?$CInterpolatedVarArrayBase@UMeshGroupMaskInfo_t@@$0A@$00V?$CGlobalInterpolationLerpFuncs@UMeshGroupMaskInfo_t@@@@@@)
// Reconstructed Source 2 CInterpolatedVarArrayBase<T>::DebugLogInfo (server.dll:0x0b2630, 143 B).

#include <stdint.h>

enum LoggingSeverity_t {
    LS_MESSAGE = 0,
    LS_DETAILED = 1,
    LS_WARNING = 2,
};

enum LoggingResponse_t {
    LR_CONTINUE = 0,
    LR_DEBUGGER = 1,
    LR_ABORT = 2,
};

class Color {
public:
    uint32_t m_Rgba;
};

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannelID, LoggingSeverity_t severity);
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int nChannelID, LoggingSeverity_t severity, Color color, const char* pszFormat, ...);

extern int LOG_INTERPOLATION; // src: server.dll:0x12873ec

struct CUtlString {
    char* m_pString;

    CUtlString() : m_pString(nullptr) {}
    ~CUtlString() {
        if (m_pString) {
            FreeMemoryBlock();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void FreeMemoryBlock(); // src: server.dll:0xbdd1b0, client.dll:0xaf4d00
};

struct InterpDebugFormat_t {
    CUtlString m_Text;
    Color m_Color;

    InterpDebugFormat_t() : m_Color{0xffffffffu} {}
};

struct MeshGroupMaskInfo_t {
    uint64_t m_nMask;
};

class IInterpolatedVarFormat {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46();
    virtual void FormatDebugInfo(const void* pData, int nCount, InterpDebugFormat_t* pOut); // slot 47 (+0x178)
};

template <typename T>
class CInterpolatedVarArrayBase : public IInterpolatedVarFormat {
public:
    // server.dll:0x0b2630 (143 B)
    virtual void DebugLogInfo(const void* pData, int nCount, const char* pszLabel) {
        InterpDebugFormat_t info;
        FormatDebugInfo(pData, nCount, &info);
        if (LoggingSystem_IsChannelEnabled(LOG_INTERPOLATION, LS_DETAILED)) {
            LoggingSystem_Log(LOG_INTERPOLATION, LS_DETAILED, info.m_Color, "%s %s", info.m_Text.Get(), pszLabel);
        }
    }
};

template class CInterpolatedVarArrayBase<MeshGroupMaskInfo_t>;
