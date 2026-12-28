#pragma once
// src: RTTI (.?AVCPanel2D@panorama@@, .?AVCTextInputHandler@panorama@@ in client.dll);
//      verified against client.dll:0xb91270, 0xbac7f0, 0xbb2ad0, 0xbb3740,
//                       0xbb6390, 0xbb63b0.
// Standalone Source 2 Panorama core panel constructors, class actions & dialog helpers header
// (reads frozen panorama_panel2d.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/panorama_panel2d.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 2. CTextInputHandler ctor (0xbb3740 33 B)
// ---------------------------------------------------------------------------
class CPanel2DInitArgBase : public CPanel2D {
public:
    CPanel2DInitArgBase(void* pInitArg, const char* pszId); // src: client.dll:0xaf5db0
};
static_assert(sizeof(CPanel2DInitArgBase) == sizeof(CPanel2D), "CPanel2DInitArgBase size");

class CTextInputHandler : public CPanel2DInitArgBase {
public:
    CTextInputHandler(void* pInitArg, const char* pszId); // 33 B
    ~CTextInputHandler() override;
};
static_assert(sizeof(CTextInputHandler) == 0x20, "CTextInputHandler size");

// ---------------------------------------------------------------------------
// 4. Debug style comparator, axis scroll dispatch, video audio stream & FileOpenDialog ops
//    (0xb91270 79 B, 0xbac7f0 36 B, 0xbb2ad0 40 B, 0xbb6390 30 B, 0xbb63b0 30 B)
// ---------------------------------------------------------------------------
extern const char* GetDebugStyleName(const void* pNode); // src: client.dll:0xbae410
int32_t CompareDebugStyleNames(const void* pA, const void* pB); // 79 B

extern void UpdateAxisScrollOffset(uint32_t* pSlot, uint32_t* pState, int32_t nAxis, void* pArg1, void* pArg2); // src: client.dll:0xbac820
struct CAxisScrollGrid {
    uint32_t m_aAxisOffsets[11]; // +0x00..+0x2c
    uint32_t m_nScrollState;     // +0x2c

    void DispatchAxisScroll(int32_t nAxis, void* pArg1, void* pArg2); // 36 B
};
static_assert(offsetof(CAxisScrollGrid, m_nScrollState) == 0x2c, "CAxisScrollGrid::m_nScrollState");

class CVideoAudioStream {
public:
    void InitStream(); // src: client.dll:0xbb2d50
    CVideoAudioStream(); // 40 B

    void* m_pOwner;         // +0x00
    void* m_pDecoder;       // +0x08
    int32_t m_nSampleRate;  // +0x10
    int32_t m_nChannels;    // +0x14
    void* m_pBufferHead;    // +0x18
    void* m_pBufferTail;    // +0x20
};
static_assert(offsetof(CVideoAudioStream, m_pBufferTail) == 0x20, "CVideoAudioStream::m_pBufferTail");

class CFileOpenDialogOps {
public:
    void NavigateUpDir();    // src: client.dll:0xbb4800
    void PopulateDirList();  // src: client.dll:0xbb6c40
    void ClearSelection();   // src: client.dll:0xbb7ed0
    void RefreshView();      // src: client.dll:0xbb8270

    bool OnNavigateUp(); // 30 B (0xbb6390)
    bool OnRefresh();    // 30 B (0xbb63b0)
};

} // namespace panorama
