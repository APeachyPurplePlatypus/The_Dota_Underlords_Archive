// src: RTTI (.?AV?$CInterpolatedVarArrayBase@UEnableRenderingInfo_t@@$0A@$00V?$CGlobalInterpolationLerpFuncs@UEnableRenderingInfo_t@@@@@@,
//            .?AV?$CInterpolatedVarProcedural@M@@)
// Reconstructed Source 2 CInterpolatedVarArrayBase / CInterpolatedVarProcedural methods:
//   - client.dll:0x255970 (34 B, 12 twins)   Interpolate()
//   - client.dll:0x2559a0 (85 B, 8 twins)    CheckInterpolateStatus()
//   - client.dll:0x258630 (112 B, 9 twins)   ResetAndCopy()
//   - client.dll:0x257e50 (374 B, 15 twins)  FormatDebugHeader()
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct Color {
    uint32_t m_Rgba;
    Color() : m_Rgba(0xFFFFFFFFu) {}
};

struct CUtlString {
    char* m_pString;

    CUtlString() : m_pString(nullptr) {}
    ~CUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    int Length() const { return m_pString ? static_cast<int>(strlen(m_pString)) : 0; }
    void Purge();                                // src: client.dll:0xaf4d00
    void Format(const char* pFormat, ...);       // src: client.dll:0xbf6df0
};

struct CFmtStr256 {
    void* m_pVtable;
    bool m_bQuietTruncation;
    char m_szBuf[256];
    int32_t m_nLength;

    CFmtStr256(const char* pszFormat, ...); // src: client.dll:0x090530
    const char* Access() const { return m_szBuf; }
};

struct InterpContextEntry {
    const char* m_pszName;
    int32_t m_nContext;
    int32_t m_nPad;
};

extern InterpContextEntry g_InterpContextTable[]; // src: client.dll:0x10a2c80
extern int32_t g_nMaxOpWidth;                     // src: client.dll:0x1052f40
extern int32_t g_nMaxNameWidth;                   // src: client.dll:0x1052f44

extern Color GetInterpContextColor(int32_t nContext); // src: client.dll:0x8bbb00

struct InterpLogHeader {
    CUtlString m_strHeader;
    Color m_Color;
};

inline const char* LookupInterpContextName(int32_t nContext) {
    for (const InterpContextEntry* p = g_InterpContextTable; p->m_pszName != nullptr; ++p) {
        if (p->m_nContext == nContext) {
            return p->m_pszName;
        }
    }
    return "__UNKNOWN__";
}

struct InterpSampleState {
    uint64_t m_Field0;
    uint32_t m_Field1;
    uint64_t m_Field2;
    uint32_t m_Field3;
    uint64_t m_Field4;
    uint32_t m_Field5;
    uint64_t m_Field6;
    uint16_t m_Field7;

    InterpSampleState()
        : m_Field0(0), m_Field1(0), m_Field2(0), m_Field3(0)
        , m_Field4(0), m_Field5(0), m_Field6(0), m_Field7(0)
    {}
};

struct InterpQueryOut {
    int32_t m_nStatus;
    int32_t m_nReserved;
};

struct CInterpolationLerpFuncs {
    void* m_pContext;
    void (*m_pfnCopy)(void* pContext, void* pValue, int nCount, void* pVar);
};

class IInterpolatedVar {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual CUtlString GetDebugName(int nDebugIndex); // slot 15 (+0x78)
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46();
    virtual void FormatDebugHeader(const char* pszOp, int nContext, InterpLogHeader* pOut); // slot 47 (+0x178)
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53();
    virtual CInterpolationLerpFuncs* GetLerpFuncs(); // slot 54 (+0x1b0)
};

#define MAX_INT(a, b) (((a) > (b)) ? (a) : (b))

template <typename T>
class CInterpolatedVarArrayBase : public IInterpolatedVar {
public:
    T* m_pValue;
    void* m_pHistory;
    int32_t m_nHistoryCount;
    int32_t m_nLastNetworkedTick;
    uint8_t m_nType;
    uint8_t m_nMaxCountBits;
    uint8_t m_nFlags;
    int8_t m_nDebugIndex;

    bool InternalInterpolate(int nMode, T* pOut, float flCurrentTime, int nInterpFlags, int nExtra);
    bool InternalSample(int nMode, InterpSampleState* pState, float flCurrentTime, int nInterpFlags, InterpQueryOut* pOut);
    bool InternalReset(int nMode, T* pValue, int nFlags);

    // client.dll:0x255970 (34 B)
    bool Interpolate(int nMode, float flCurrentTime, int nInterpFlags, int nExtra) {
        return InternalInterpolate(nMode, m_pValue, flCurrentTime, nInterpFlags, nExtra);
    }

    // client.dll:0x2559a0 (85 B)
    bool CheckInterpolateStatus(int nMode, float flCurrentTime, int nInterpFlags) {
        InterpSampleState state;
        InterpQueryOut out;
        InternalSample(nMode, &state, flCurrentTime, nInterpFlags, &out);
        return out.m_nStatus == 0;
    }

    // client.dll:0x258630 (112 B)
    bool ResetAndCopy(int nMode, int nFlags) {
        int nCount = m_nMaxCountBits & 0x3F;
        T* pValue = m_pValue;
        CInterpolationLerpFuncs* pFuncs = GetLerpFuncs();
        pFuncs->m_pfnCopy(pFuncs->m_pContext, pValue, nCount, this);
        return InternalReset(nMode, m_pValue, nFlags);
    }

    // client.dll:0x257e50 (374 B)
    virtual void FormatDebugHeader(const char* pszOp, int nContext, InterpLogHeader* pOut) override {
        CUtlString strName = GetDebugName(m_nDebugIndex >> 2);
        int nName = MAX_INT(strName.Length(), g_nMaxNameWidth);
        g_nMaxNameWidth = nName;
        g_nMaxOpWidth = MAX_INT(static_cast<int>(strlen(pszOp)), g_nMaxOpWidth);

        CFmtStr256 fmt("%%%d.%ds [%%3.3s] (%%5d) %%%d.%ds:", g_nMaxOpWidth, g_nMaxOpWidth, g_nMaxNameWidth, g_nMaxNameWidth);

        pOut->m_strHeader.Format(fmt.Access(), pszOp, LookupInterpContextName(nContext), m_nLastNetworkedTick, strName.Get());
        pOut->m_Color = GetInterpContextColor(nContext);
    }
};

template class CInterpolatedVarArrayBase<float>;
