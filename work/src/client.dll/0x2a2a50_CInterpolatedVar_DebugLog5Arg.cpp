// src: RTTI (.?AV?$CInterpolatedVarArrayProceduralUsingOwnerLerp@VAnimationOperationHistory_t@@$03VC_BaseAnimatingController@@@@,
//            .?AV?$CInterpolatedVarArrayProcedural@M$0BI@@@)
// Reconstructed Source 2 CInterpolatedVarArrayProcedural<T>::DebugInterpolate() (client.dll:0x2a2a50 & 0x60ccd0, 368 B).
// LTCG interprocedural alias analysis proves FormatDebugLines() does not escape &vecLines, caching m_Size (ebp)
// and m_pMemory (rsi) across LoggingSystem_Log() and ~CUtlVector().
// Compiler: MSVC 14.29.30037 (`--profile valve /GL` linked via `link_ltcg.sh`)

#include <stddef.h>
#include <stdint.h>

enum LoggingSeverity_t {
    LS_MESSAGE = 0,
    LS_DETAILED = 1,
    LS_WARNING = 2,
};

struct Color {
    uint32_t m_Rgba;
};

__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannelID, LoggingSeverity_t severity);
__declspec(dllimport) int LoggingSystem_Log(int nChannelID, LoggingSeverity_t severity, Color color, const char* pszFormat, ...);

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize);
    virtual void v2();
    virtual void* Realloc(void* pMem, size_t nSize);
    virtual void v4();
    virtual void Free(void* pMem); // slot 5 (+0x28)
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;
extern int LOG_INTERPOLATION; // src: client.dll:0x115f97c

struct CUtlString {
    char* m_pString;

    CUtlString() : m_pString(nullptr) {}
    ~CUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Purge(); // src: client.dll:0xaf4d00
};

template <typename T>
struct CUtlMemory {
    enum {
        EXTERNAL_FLAGS = 0xC0000000
    };

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    CUtlMemory() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
    ~CUtlMemory() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct CUtlVector {
    int m_Size;
    CUtlMemory<T> m_Memory;

    CUtlVector() : m_Size(0), m_Memory() {}
    ~CUtlVector() {
        for (int i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~T();
        }
        m_Size = 0;
        m_Memory.Purge();
    }

    int Count() const { return m_Size; }
    T& operator[](int i) { return m_Memory.m_pMemory[i]; }
};
static_assert(sizeof(CUtlVector<CUtlString>) == 0x18, "CUtlVector size");

struct InterpDebugContext_t {
    CUtlString m_strLabel;
    Color m_Color;

    InterpDebugContext_t() : m_strLabel(), m_Color{ 0xFFFFFFFFu } {}
};
static_assert(sizeof(InterpDebugContext_t) == 0x10, "InterpDebugContext_t size");

class IInterpolatedVar {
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
    virtual void GetDebugLogContext(const char* pszTag, int nIndex, InterpDebugContext_t* pOut); // slot 47 (+0x178)
};

extern char* AllocDebugLine(int nIndex, float flTime, int nFlags, int nExtra, int nExtra2, int k);

template <typename T>
class CInterpolatedVarArrayProcedural : public IInterpolatedVar {
public:
    void FormatDebugLines(CUtlVector<CUtlString>& vecOut, int nIndex, float flTime, int nFlags, int nExtra, int nExtra2); // src: client.dll:0x2a4110

    // client.dll:0x2a2a50 & 0x60ccd0 (368 B, 2x twins)
    void DebugInterpolate(int nIndex, float flTime, int nFlags, int nExtra, int nExtra2) {
        CUtlVector<CUtlString> vecLines;
        FormatDebugLines(vecLines, nIndex, flTime, nFlags, nExtra, nExtra2);

        InterpDebugContext_t ctx;
        GetDebugLogContext("interp", nIndex, &ctx);

        for (int i = 0; i < vecLines.Count(); ++i) {
            if (LoggingSystem_IsChannelEnabled(LOG_INTERPOLATION, LS_DETAILED)) {
                LoggingSystem_Log(LOG_INTERPOLATION, LS_DETAILED, ctx.m_Color, "%s\n", vecLines[i].Get());
            }
        }
    }
};

template <typename T>
void CInterpolatedVarArrayProcedural<T>::FormatDebugLines(CUtlVector<CUtlString>& vecOut, int nIndex, float flTime, int nFlags, int nExtra, int nExtra2) {
    if (nFlags <= 0) {
        return;
    }
    if (vecOut.m_Memory.m_nAllocationCount < 16) {
        vecOut.m_Memory.m_pMemory = static_cast<CUtlString*>(g_pMemAlloc->Alloc(sizeof(CUtlString) * 16));
        vecOut.m_Memory.m_nAllocationCount = 16;
    }
    CUtlString* pBuf = vecOut.m_Memory.m_pMemory;
    int n = 0;
    for (int k = 0; k < 16; ++k) {
        char* s = AllocDebugLine(nIndex, flTime, nFlags, nExtra, nExtra2, k);
        if (!s) break;
        pBuf[n].m_pString = s;
        ++n;
        if (nFlags & 1) pBuf[n - 1].m_pString = AllocDebugLine(nIndex + 1, flTime, nFlags, nExtra, nExtra2, k);
        if (nFlags & 2) pBuf[n - 1].m_pString = AllocDebugLine(nIndex + 2, flTime, nFlags, nExtra, nExtra2, k);
        if (nFlags & 4) pBuf[n - 1].m_pString = AllocDebugLine(nIndex + 3, flTime, nFlags, nExtra, nExtra2, k);
    }
    vecOut.m_Size = n;
}

template void CInterpolatedVarArrayProcedural<float>::DebugInterpolate(int, float, int, int, int);

extern "C" {
__declspec(dllexport) void CallInterpFormat5A(CInterpolatedVarArrayProcedural<float>* p, CUtlVector<CUtlString>& v, int a, float b, int c, int d, int e) { p->FormatDebugLines(v, a, b, c, d, e); }
__declspec(dllexport) void CallInterpFormat5B(CInterpolatedVarArrayProcedural<float>* p, CUtlVector<CUtlString>& v, int a, float b, int c, int d, int e) { p->FormatDebugLines(v, a + 1, b, c, d, e); }
__declspec(dllexport) void CallInterpFormat5C(CInterpolatedVarArrayProcedural<float>* p, CUtlVector<CUtlString>& v, int a, float b, int c, int d, int e) { p->FormatDebugLines(v, a + 2, b, c, d, e); }
}
