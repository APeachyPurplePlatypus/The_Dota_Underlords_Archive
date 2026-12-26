#pragma once
// src: RTTI (.?AVCCommentary_SaveRestoreBlockHandler@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x8105c0 (57 B).
// Standalone Source 2 server CCommentary_SaveRestoreBlockHandler header.

#include <stddef.h>
#include <stdint.h>

struct datamap_t;

namespace CommentarySaveRestoreDetail {

class ICommentaryRestore {
public:
    virtual void R00(); virtual void R01(); virtual void R02(); virtual void R03();
    virtual void ReadAll(void* pObject, datamap_t* pMap); // slot 4 (+0x20)
    virtual void R05(); virtual void R06(); virtual void R07();
    virtual void R08(); virtual void R09(); virtual void R10(); virtual void R11();
    virtual void R12(); virtual void R13();
    virtual int32_t ReadShort(int16_t* pValue, int32_t nCount, int32_t nFlags); // slot 14 (+0x70)
    virtual void R15(); virtual void R16(); virtual void R17(); virtual void R18();
    virtual void R19(); virtual void R20(); virtual void R21(); virtual void R22();
    virtual void R23(); virtual void R24(); virtual void R25(); virtual void R26();
    virtual void R27(); virtual void R28(); virtual void R29(); virtual void R30();
    virtual void R31(); virtual void R32(); virtual void R33(); virtual void R34();
    virtual void R35(); virtual void R36(); virtual void R37();
    virtual int32_t ReadData(void* pData, int32_t nSize, int32_t nBytes); // slot 38 (+0x130)
};

extern int16_t g_nCommentarySaveVersion; // src: server.dll:0x118eeb0

} // namespace CommentarySaveRestoreDetail

// ---- CCommentary_SaveRestoreBlockHandler ----
class CCommentary_SaveRestoreBlockHandler {
public:
    virtual ~CCommentary_SaveRestoreBlockHandler();
    void ReadRestoreHeaders(CommentarySaveRestoreDetail::ICommentaryRestore* pRestore); // server.dll:0x8105c0 (57 B)

    void Restore(CommentarySaveRestoreDetail::ICommentaryRestore* pRestore); // slot 7, server.dll:0x810600

    bool m_bDoLoad; // +0x08
};
static_assert(offsetof(CCommentary_SaveRestoreBlockHandler, m_bDoLoad) == 0x08, "m_bDoLoad");
