#pragma once
// src: RTTI (.?AVCFlexSceneFileManager@@, .?AVIFlexSceneFileManager@@ via client_flexscene.h);
//      str ("expressions", "%s/*.*", ".", "..", "%s/%s", "vfe");
//      imp:tier0.dll!V_snprintf, V_GetFileExtension, V_stricmp_fast, _V_StripExtension, V_FixSlashes;
//      disasm server.dll:0x948250 / client.dll:0x88fee0 (461 B x2).
// Standalone filesystem handle & interface for CFlexSceneFileManager::LoadAllSceneFiles
// (reads client_flexscene.h read-only; zero ODR clash with saverestore_filesystem.h).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <emmintrin.h>

#include "client_flexscene.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) void _V_StripExtension(const char* in, char* out, int outLen);
__declspec(dllimport) void V_FixSlashes(char* pname, char separator);
}

class IFlexFileSystem;

struct CFlexFileFindHandle {
    IFlexFileSystem* m_pFileSystem; // +0x00
    uint64_t m_hHandle;             // +0x08

    CFlexFileFindHandle() {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setzero_si128());
    }
    ~CFlexFileFindHandle();
};
static_assert(sizeof(CFlexFileFindHandle) == 0x10, "CFlexFileFindHandle size");

class IFlexFileSystem {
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
    virtual void v40() = 0;
    virtual const char* FindFirst(const char* pWildCard, CFlexFileFindHandle* pHandle) = 0; // slot 41 (+0x148)
    virtual const char* FindNext(CFlexFileFindHandle* pHandle) = 0;                         // slot 42 (+0x150)
    virtual bool FindIsDirectory(CFlexFileFindHandle* pHandle) = 0;                         // slot 43 (+0x158)
    virtual void FindClose(CFlexFileFindHandle* pHandle) = 0;                               // slot 44 (+0x160)
};

inline CFlexFileFindHandle::~CFlexFileFindHandle() {
    if (m_pFileSystem) {
        m_pFileSystem->FindClose(this);
    }
}

extern IFlexFileSystem* g_pFlexFullFileSystem;
