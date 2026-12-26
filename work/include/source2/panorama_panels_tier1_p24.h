#pragma once
// src: RTTI (.?AVCCarousel@panorama@@, .?AVCMoviePlayer@panorama@@, .?AVCMoviePanel@panorama@@,
//            .?AVCDelayLoadList@panorama@@, .?AVCTextEntry@panorama@@, .?AVCCarouselNav@panorama@@,
//            .?AVCDebugLayout@panorama@@, .?AVCDebugStyleBlock@panorama@@, .?AVCGrid@panorama@@);
//      imp:vstdlib.dll!RegisterStringToken;
//      str "CIKInterpolationState::GetDebugSpeedString: TODO",
//          "CIKInterpolationState::GetDebugString: TODO";
//      verified against client.dll:0xb17240, 0xb582e0, 0xb58370, 0xb621a0, 0xb69a70, 0xb77540,
//                                  0xb7ead0, 0xb88d50, 0xb95800, 0xb9b3a0, 0xc244e0, 0xc24510,
//                                  0xaf0290, 0xc1f200, 0xb32370, 0xaf4470, 0xbf9780, 0xc29c80,
//                                  0xc094e0, 0xc23090, 0xc13f80, 0xc14930, 0xaf3910.
// Standalone Source 2 client Panorama panel factories & Tier1/IK/Model helpers
// (reads frozen panorama_panel2d.h, panorama_style_factory_p24.h, client_interpolated_var_ops.h,
//  tier1_containers.h 100% read-only; zero pad virtuals, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/panorama_style_factory_p24.h"
#include "source2/client_interpolated_var_ops.h"

extern "C" {
__declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszStr, const char* pszEnd, bool bCaseSensitive); // src: imp:vstdlib.dll!RegisterStringToken
}

namespace panorama {

// ---------------------------------------------------------------------------
// 1. Panorama DECLARE_PANEL_CLASS factories (reuses frozen IUIPanel::ClientPtr()!)
// ---------------------------------------------------------------------------
extern void* ConstructCarouselPanel(void* pMem, CPanel2D* pParent, const char* pszId);        // src: client.dll:0xb144f0
extern void* ConstructMoviePlayerPanel(void* pMem, CPanel2D* pParent, const char* pszId);     // src: client.dll:0xb55300
extern void* ConstructMoviePanel(void* pMem, CPanel2D* pParent, const char* pszId);           // src: client.dll:0xb55090
extern void* ConstructDelayLoadListPanel(void* pMem, CPanel2D* pParent, const char* pszId);   // src: client.dll:0xb613a0
extern void* ConstructTextEntryPanel(void* pMem, CPanel2D* pParent, const char* pszId);       // src: client.dll:0xb660b0
extern void* ConstructCarouselNavPanel(void* pMem, CPanel2D* pParent, const char* pszId);     // src: client.dll:0xb768b0
extern void* ConstructDebugLayoutPanel(void* pMem, CPanel2D* pParent, const char* pszId);     // src: client.dll:0xb86790
extern void* ConstructDebugStyleBlockPanel(void* pMem, CPanel2D* pParent, const char* pszId); // src: client.dll:0xb91790
extern void* ConstructGridPanel(void* pMem, CPanel2D* pParent, const char* pszId);            // src: client.dll:0xb996f0
extern void* ConstructContextPanel4(void* pMem, CPanel2D* pParent, const char* pszId, void* pExtra); // src: client.dll:0xb7a960

void* CreatePanelCarousel(const char* pszId, IUIPanel* pParent);        // 0xb17240 (129 B)
void* CreatePanelMoviePlayer(const char* pszId, IUIPanel* pParent);     // 0xb582e0 (129 B)
void* CreatePanelMoviePanel(const char* pszId, IUIPanel* pParent);      // 0xb58370 (129 B)
void* CreatePanelDelayLoadList(const char* pszId, IUIPanel* pParent);   // 0xb621a0 (129 B)
void* CreatePanelTextEntry(const char* pszId, IUIPanel* pParent);       // 0xb69a70 (129 B)
void* CreatePanelCarouselNav(const char* pszId, IUIPanel* pParent);     // 0xb77540 (129 B)
void* CreatePanelDebugLayout(const char* pszId, IUIPanel* pParent);     // 0xb88d50 (129 B)
void* CreatePanelDebugStyleBlock(const char* pszId, IUIPanel* pParent); // 0xb95800 (129 B)
void* CreatePanelGrid(const char* pszId, IUIPanel* pParent);            // 0xb9b3a0 (129 B)
void* CreatePanelContextRoot(const char* pszId, IUIPanel* pParent);     // 0xb7ead0 (106 B)

// ---------------------------------------------------------------------------
// 2. Small Panorama helpers (0xaf4470, 0xb32370, 0xaf3910)
// ---------------------------------------------------------------------------
extern void* g_pPanoramaGlobalInitTarget;           // src: client.dll:0x1121670
extern void RegisterPanoramaGlobalSubsystems();     // src: client.dll:0xaf5860
extern void FinalizePanoramaGlobalTarget(void* p);  // src: client.dll:0xb14230
void InitPanoramaGlobalTarget(void* pTarget);       // 0xaf4470 (32 B)

class IStyleValueComparable {
public:
    virtual ~IStyleValueComparable() {}
    virtual uint8_t GetValueKind() const = 0; // slot 1 (+0x08)

    uint64_t m_nPayload; // +0x08
};
extern bool CompareStylePayloadEqual(const uint64_t* pA, const uint64_t* pB); // src: client.dll:0x8f040
bool CompareStyleValueKind2(const IStyleValueComparable* pThis, const IStyleValueComparable* pOther); // 0xb32370 (65 B)

extern void* InitPanoramaSymbolTableImpl(void* pMem, int32_t nBlockSize, void* pA, void* pB, bool bCaseInsensitive); // src: client.dll:0xc067a0

struct CPanoramaSymbolPool {
    int32_t m_nCount;          // +0x00
    int32_t m_nGrowSize;       // +0x04
    int32_t m_nBucketCount;    // +0x08
    void* m_pBuckets;          // +0x10
    void* m_pTail;             // +0x18
    void* m_pStringTable;      // +0x20
    bool m_bOwnsStringTable;   // +0x28

    void Init(int32_t nGrowSize, void* pExternalTable); // 0xaf3910 (105 B)
};
static_assert(offsetof(CPanoramaSymbolPool, m_bOwnsStringTable) == 0x28, "CPanoramaSymbolPool::m_bOwnsStringTable");

} // namespace panorama

// ---------------------------------------------------------------------------
// 3. IK / Model / Tier1 / RR2 / Dispatch helpers (reuses frozen CIKInterpolationState & CUtlString!)
// ---------------------------------------------------------------------------
class CIKInterpolationStateOps : public CIKInterpolationState {
public:
    CUtlString* GetDebugSpeedString(CUtlString* pOut) const; // 0xc244e0 (40 B)
    CUtlString* GetDebugString(CUtlString* pOut) const;      // 0xc24510 (40 B)
};
static_assert(sizeof(CIKInterpolationStateOps) == sizeof(CIKInterpolationState), "CIKInterpolationStateOps size");

extern const char** LookupStudioEntryPtr(const void* pStudioHdr, int32_t nIndex, int32_t nFlags); // src: client.dll:0xaed270
const char* GetStudioModelBoneName(const void* pStudioHdr, int32_t nIndex); // 0xaf0290 (59 B)

struct CStringSliceTokenSrc {
    void* m_pOwner;     // +0x00
    void* m_pMeta;      // +0x08
    const char* m_pBeg; // +0x10
    const char* m_pEnd; // +0x18

    uint32_t* MakeStringToken(uint32_t* pOut) const; // 0xc1f200 (107 B)
};
extern uint32_t HashStringRangeMurmur(const char* pszBeg, int32_t nLen, uint32_t nSeed); // src: client.dll:0xbf8900
extern bool g_bTrackSliceStringTokens; // src: client.dll:0x112d9a8

extern void InitSubObjectZero(void* pObj, void* pArg, int32_t nFlags); // src: client.dll:0xbfa550
void* ConstructSubObjectZero(void* pObj, void* pArg); // 0xbf9780 (26 B)

extern void DispatchFlagsHelper(void* pObj, int32_t nZero, void* pArg, bool bFlagA, bool bFlagB); // src: client.dll:0xc29ca0
void ForwardFlagsZero(void* pObj, void* pArg, bool bFlagA, bool bFlagB); // 0xc29c80 (28 B)

extern void WriteBitfieldFloat(void* pWriter, const float* pVal, int32_t nBits); // src: client.dll:0xc08ec0
void WriteRawFloat32(void* pWriter, float flVal); // 0xc094e0 (31 B)

struct CNamedStringHolder {
    void* m_pMeta;       // +0x00
    const char* m_pName; // +0x08

    void ForwardNamedZero(void* pArg, int32_t nMode, bool bFlag) const; // 0xc23090 (45 B)
};
extern void DispatchNamedHelper(const char* pszName, int32_t nZero, void* pArg, int32_t nMode, bool bFlag); // src: client.dll:0xc23120

extern void DispatchMod4NonZeroA(void* pA, void* pB, void* pC, void* pD, int32_t a5, const int32_t* pCnt, int32_t a7, int32_t a8); // src: client.dll:0xc13280
extern void DispatchMod4ZeroA(void* pA, void* pB, void* pC, void* pD, int32_t a5, const int32_t* pCnt, int32_t a7, int32_t a8);    // src: client.dll:0xc13a10
void SelectMod4DispatchA(void* pA, void* pB, void* pC, void* pD, int32_t a5, const int32_t* pCnt, int32_t a7, int32_t a8); // 0xc13f80 (85 B)

extern void DispatchMod4NonZeroB(void* pA, void* pB, void* pC, void* pD, int32_t a5, const int32_t* pCnt, int32_t a7, int32_t a8); // src: client.dll:0xc13fe0
extern void DispatchMod4ZeroB(void* pA, void* pB, void* pC, void* pD, int32_t a5, const int32_t* pCnt, int32_t a7, int32_t a8);    // src: client.dll:0xc144a0
void SelectMod4DispatchB(void* pA, void* pB, void* pC, void* pD, int32_t a5, const int32_t* pCnt, int32_t a7, int32_t a8); // 0xc14930 (85 B)
