#pragma once
// src: RTTI (.?AVCTransformScale3D@panorama@@, .?AVCMoviePanel@panorama@@ in client.dll);
//      imp:tier0.dll!V_stricmp_fast, tier0.dll!_V_strnicmp_fast, tier0.dll!V_atof;
//      str " ;{}:", "unset", "repeat", "space", "round", "no-repeat",
//          "none", "underline", "line-through", "dotted", "dashed", "dashed-light",
//          "uppercase", "lowercase", "infinite", "int32", "scrollbehavior", "bool",
//          "ContextMenuFadoutTime";
//      verified against client.dll:0xb395e0..0xb69ce7 (Panorama style parsers, enum lookup tables,
//      pool destroyers, symbol hash, CTransformScale3D::Clone, movie/settings/render-texture/
//      delay-load-list/scheduled-event/context-menu/focus helpers).
// Standalone Source 2 Panorama CSS parser, enum lookup, and widget helper declarations
// (reads frozen panorama_style_border.h, panorama_style_props_p19.h, panorama_style_p16.h,
//  panorama_style_p18.h, panorama_fillcolor_p17.h, and panorama_style_opacitymask.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <float.h>

#include "source2/tier1/utlbuffer.h"
#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"
#include "source2/panorama_style_p18.h"
#include "source2/panorama_fillcolor_p17.h"
#include "source2/panorama_style_opacitymask.h"

extern "C" {
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: imp:tier0.dll!_V_strnicmp_fast
}

namespace panorama {

// ---------------------------------------------------------------------------
// 1. Style value parsers & enum lookup tables (client.dll:0xb395e0..0xb3cf1d, 0xb4f120)
// ---------------------------------------------------------------------------
bool BParseStyleLengthPairImpl(CStyleLength* pX, CStyleLength* pY, const char* pszText, const char** ppEnd, float flDefault); // src: client.dll:0xb395e0 (136 B)
uint8_t ParseBackgroundRepeatEnumImpl(const char* pszText);                                                                   // src: client.dll:0xb3cd60 (109 B)
int8_t ParseTextDecorationEnumImpl(const char* pszText);                                                                      // src: client.dll:0xb3cdd0 (109 B)
int8_t ParseTextDecorationStyleEnumImpl(const char* pszText);                                                                 // src: client.dll:0xb3ce40 (109 B)
int8_t ParseTextTransformEnumImpl(const char* pszText);                                                                       // src: client.dll:0xb3ceb0 (109 B)
bool BParseAnimationIterationCount(float* pOut, const char* pszText, const char** ppEnd);                                     // src: client.dll:0xb4f120 (123 B)

// ---------------------------------------------------------------------------
// 2. Style CSS lexer helpers (client.dll:0xb3c4f0)
// ---------------------------------------------------------------------------
class CStyleParseLexer {
public:
    // src: guess - client.dll:0xb3c360 consumes a CSS line or block comment.
    bool ReadStyleComment(char* output, unsigned capacity);
    // src: guess - client.dll:0xb3c510 uses the full 32-bit output capacity.
    bool ReadTokenWithDelimiters(char* output, unsigned capacity, const char* delimiters, unsigned count);
    bool ReadDefaultToken(char* output, unsigned capacity); // src: client.dll:0xb3c4f0

    CUtlBuffer m_Input;
};
static_assert(offsetof(CStyleParseLexer, m_Input) == 0, "Style lexer input");
static_assert(offsetof(CUtlBuffer, m_nError) == 0x18, "Style lexer buffer error");

// ---------------------------------------------------------------------------
// 3. CTransformScale3D::Clone (client.dll:0xb3c990, 76 B)
// ---------------------------------------------------------------------------
class CTransformScale3D : public CTransform3D {
public:
    CTransformScale3D(float flX, float flY, float flZ) : m_flScaleX(flX), m_flScaleY(flY), m_flScaleZ(flZ) {}
    ~CTransformScale3D() override;
    void v01() override;
    VMatrix GetTransformMatrix(float flParentWidth, float flParentHeight) const override;
    CTransform3D* Clone() const override; // src: client.dll:0xb3c990 (76 B)
    void ApplyUIScale(const Vector& vecScale) override;

    float m_flScaleX; // +0x08
    float m_flScaleY; // +0x0c
    float m_flScaleZ; // +0x10
};
static_assert(sizeof(CTransformScale3D) == 0x18, "CTransformScale3D size");

// ---------------------------------------------------------------------------
// 4. FillBrush RemoveAll, 0x40-byte EnsureCapacity, Pool Destroyers & Symbol Hash
// ---------------------------------------------------------------------------
class CBrushVectorRemoveOps : public CFillBrushCollection::CBrushVector {
public:
    void RemoveAllElements(); // src: client.dll:0xb4f2f0 (119 B)
};

struct CStyleKeyFrameEntry {
    uint64_t m_nKeyId;       // +0x00
    float m_flPercent;       // +0x08
    float m_flDuration;      // +0x0c
    void* m_pStyleSet;       // +0x10
    void* m_pPropertyList;   // +0x18
    double m_flStartTime;    // +0x20
    double m_flEndTime;      // +0x28
    uint64_t m_nFlags;       // +0x30
    uint64_t m_nGeneration;  // +0x38
};
static_assert(sizeof(CStyleKeyFrameEntry) == 0x40, "CStyleKeyFrameEntry size");

struct CStyleKeyFrameVector : public CUtlVector<CStyleKeyFrameEntry, CUtlMemoryFree<CStyleKeyFrameEntry>> {
    void EnsureKeyFrameCapacity(int nNum); // src: client.dll:0xb52920 (103 B)
};

// Pool free helper (src: client.dll:0xc07900)
template <typename T>
struct CStylePropertyPoolFree {
    void FreeRaw(void* pMem); // src: client.dll:0xc07900
};
extern CStylePropertyPoolFree<CStylePropertyPosition> g_PositionPropertyPoolFree; // src: client.dll:0x1122d38
extern CStylePropertyPoolFree<CStylePropertyWidth> g_WidthPropertyPoolFree;       // src: client.dll:0x1122cd0

void DestroyStylePropertyPosition(CStyleProperty* pProp); // src: client.dll:0xb52990 (41 B)
void DestroyStylePropertyWidth(CStyleProperty* pProp);    // src: client.dll:0xb529c0 (41 B)

extern uint32_t PanoramaMurmurHash2(const void* pKey, int nLen, uint32_t nSeed); // src: client.dll:0xbf8860
uint32_t HashStyleSymbol(const CStyleSymbol* pSym);                              // src: client.dll:0xb52ca0 (37 B)

// ---------------------------------------------------------------------------
// 5. Movie / Settings panel playback & factory helpers (client.dll:0xb584d0..0xb5ee11)
// ---------------------------------------------------------------------------
class IMoviePlayerHandle {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void Resume();             // slot 3 (+0x18)
    virtual void v04();
    virtual void Pause();              // slot 5 (+0x28)
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void SetVideoHeight(int h);// slot 9 (+0x48)
    virtual int GetPlaybackState();    // slot 10 (+0x50)
};

class IMovieHostPanel {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077();
    virtual void EnsureLayoutReady();  // slot 78 (+0x270)
    virtual void v079();
    virtual void OnMovieEnded();       // slot 80 (+0x280)
    virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088();
    virtual void v089(); virtual void v090(); virtual void v091(); virtual void v092();
    virtual void v093(); virtual void v094(); virtual void v095(); virtual void v096();
    virtual void v097(); virtual void v098(); virtual void v099(); virtual void v100();
    virtual void v101(); virtual void v102();
    virtual float GetActualLayoutHeight(); // slot 103 (+0x338)
};

class IMovieAudioDevice {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void SetVolume(bool bUnmuted, float flVolume); // slot 6 (+0x30)
};

class IMovieSoundEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual IMovieAudioDevice* GetAudioDevice(); // slot 21 (+0xa8)
};
extern IMovieSoundEngine* g_pMovieSoundEngine; // src: client.dll:0x1121670

class CMoviePlaybackCtrl {
public:
    virtual ~CMoviePlaybackCtrl();

    void SetVolumeInternal(float flVol);                  // src: client.dll:0xb5c810
    void SetPlayerInternal(IMoviePlayerHandle* pPlayer);  // src: client.dll:0xaff0b0

    bool OnPanelUnpaused();                               // src: client.dll:0xb59870 (56 B, exact-refs)
    bool OnAudioVolumeEvent(uint8_t eKind, float flVol);  // src: client.dll:0xb59bd0 (24 B)
    bool OnPanelPaused();                                 // src: client.dll:0xb59bf0 (57 B, exact-refs)
    bool OnMovieStopped(IMoviePlayerHandle* pPlayer);     // src: client.dll:0xb59e80 (46 B)
    bool OnSetGlobalVolume(float flVol);                  // src: client.dll:0xb59fa0 (55 B)
    void OnLayoutChanged();                               // src: client.dll:0xb5b4a0 (66 B, exact-refs)

    IMovieHostPanel* m_pPanel;       // +0x08
    void* m_pParentPanel;            // +0x10
    void* m_pEventTarget;            // +0x18
    IMoviePlayerHandle* m_pPlayer;   // +0x20
    bool m_bPaused;                  // +0x28
};
static_assert(offsetof(CMoviePlaybackCtrl, m_pPlayer) == 0x20, "CMoviePlaybackCtrl::m_pPlayer");
static_assert(offsetof(CMoviePlaybackCtrl, m_bPaused) == 0x28, "CMoviePlaybackCtrl::m_bPaused");
static_assert(sizeof(CMoviePlaybackCtrl) == 0x30, "CMoviePlaybackCtrl size");

class IUIPanelFactoryParent {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void* GetPanel2D(); // slot 7 (+0x38)
};

class CMovieOverlayPanel : public CMoviePlaybackCtrl {
public:
    CMovieOverlayPanel(void* pParent2D, const char* pszId); // src: client.dll:0xb55a90
    void* m_pOverlayTarget; // +0x30
    uint64_t m_nOverlayFlags; // +0x38
};
static_assert(sizeof(CMovieOverlayPanel) == 0x40, "CMovieOverlayPanel size");

class CSettingsEnumDropDownPanel : public CMoviePlaybackCtrl {
public:
    CSettingsEnumDropDownPanel(void* pParent2D, const char* pszId); // src: client.dll:0xb5e...
    void* m_pDropDownMenu;   // +0x30
    void* m_pConVarRef;      // +0x38
    uint64_t m_nActiveValue; // +0x40
};
static_assert(sizeof(CSettingsEnumDropDownPanel) == 0x48, "CSettingsEnumDropDownPanel size");

CMovieOverlayPanel* CreateMovieOverlayPanel(const char* pszId, IUIPanelFactoryParent* pParent);           // src: client.dll:0xb584d0 (129 B)
CSettingsEnumDropDownPanel* CreateSettingsDropDownPanel(const char* pszId, IUIPanelFactoryParent* pParent); // src: client.dll:0xb5ed90 (129 B)

struct CPanelSym16 {
    uint16_t m_nId;
    CPanelSym16(const char* pszName); // src: client.dll:0xaff4f0
    CPanelSym16(const CPanelSym16& rhs) : m_nId(rhs.m_nId) {}
};
static_assert(sizeof(CPanelSym16) == 2, "CPanelSym16 size");

extern const char* g_pszSettingsTargetAttr; // src: client.dll:0x104ce00

class CSettingsDropDownOps {
public:
    bool BaseOnPropertyChanged(CPanelSym16 sym); // src: client.dll:0x074440
    bool OnPropertyChanged(const CPanelSym16* pSym); // src: client.dll:0xb5e600 (83 B)
};

// src: client.dll:0xb61320 (ref-counted texture holder with atomic refcount at +0x08)
class IRefCountedRenderTexture {
public:
    virtual ~IRefCountedRenderTexture(); // slot 0 (+0x00)
    virtual bool OnZeroRefCount();       // slot 1 (+0x08)

    // volatile: MSVC _InterlockedIncrement/_InterlockedExchangeAdd requires volatile long* (client.dll:0xb61320 lock inc/xadd)
    volatile long m_nRefCount;           // +0x08
};
static_assert(offsetof(IRefCountedRenderTexture, m_nRefCount) == 0x08, "IRefCountedRenderTexture::m_nRefCount");

class CRenderTextureSlotPanel {
public:
    virtual ~CRenderTextureSlotPanel();
    void MarkRenderDirty(void* pArg); // src: client.dll:0xaff0b0
    void SetRenderTexture(IRefCountedRenderTexture* pTex, bool bOwned); // src: client.dll:0xb61320 (127 B)

    void* m_pPanel;                        // +0x08
    void* m_pParentPanel;                  // +0x10
    void* m_pEventTarget;                  // +0x18
    IRefCountedRenderTexture* m_pTexture;  // +0x20
    bool m_bTextureOwned;                  // +0x28
};
static_assert(offsetof(CRenderTextureSlotPanel, m_pTexture) == 0x20, "CRenderTextureSlotPanel::m_pTexture");
static_assert(offsetof(CRenderTextureSlotPanel, m_bTextureOwned) == 0x28, "CRenderTextureSlotPanel::m_bTextureOwned");

// ---------------------------------------------------------------------------
// 6. DelayLoadList / ScheduledEvent / ContextMenu / TextEntry helpers (client.dll:0xb626c0..0xb69ce7)
// ---------------------------------------------------------------------------
class CDelayLoadScrollDispatch {
public:
    void ScrollToItem(int nIndex, bool bSmooth, bool bImmediate); // src: client.dll:0xb63570
    bool OnScrollToItemEvent(void* pUnused, int nIndex, bool bSmooth, bool bImmediate); // src: client.dll:0xb626c0 (33 B)
};

extern void RegisterScrollEventDescriptor(void* pOutDesc, const char* const* ppArgTypes, int nArgCount, void* pMeta); // src: client.dll:0xaf5110
void* BuildScrollBehaviorEventDesc(void* pOutDesc, void* pMeta); // src: client.dll:0xb62730 (73 B)

struct CUIHandle64 {
    uint32_t m_nIndex;
    uint32_t m_nSerial;

    bool operator==(const CUIHandle64& rhs) const {
        return m_nIndex == rhs.m_nIndex && m_nSerial == rhs.m_nSerial;
    }
    bool operator!=(const CUIHandle64& rhs) const {
        return m_nIndex != rhs.m_nIndex || m_nSerial != rhs.m_nSerial;
    }
};
static_assert(sizeof(CUIHandle64) == 8, "CUIHandle64 size");

extern CUIHandle64 g_InvalidUIHandle; // src: client.dll:0x1052a50

class IUIScheduleEngine {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009();
    virtual double GetFrameTime(); // slot 10 (+0x50)
    virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018();
    virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022();
    virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026();
    virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030();
    virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void* ResolvePanelHandle(const CUIHandle64* pHandle); // slot 35 (+0x118)
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144();
    virtual void CancelScheduledEvent(int nEventId); // slot 145 (+0x488)
    virtual double GetCurrentTime();                 // slot 146 (+0x490)
    virtual void v147(); virtual void v148(); virtual void v149(); virtual void v150();
    virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154();
    virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158();
    virtual void v159(); virtual void v160(); virtual void v161(); virtual void v162();
    virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166();
    virtual void v167(); virtual void v168();
    virtual void SetFocusPanel(void* pPanel);        // slot 169 (+0x548)
};
extern IUIScheduleEngine* g_pUIScheduleEngine; // src: client.dll:0x1121670

struct CUIScheduledEventHandle {
    double m_flTriggerTime; // +0x00
    int32_t m_nEventId;     // +0x08

    void Cancel();            // src: client.dll:0xb63aa0 (74 B)
    bool IsScheduled() const; // src: client.dll:0xb63af0 (58 B)
};
static_assert(offsetof(CUIScheduledEventHandle, m_nEventId) == 0x08, "CUIScheduledEventHandle::m_nEventId");

extern "C" __declspec(dllimport) double V_atof(const char* pStr); // src: imp:tier0.dll!V_atof

class CContextMenuFadeHelper {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078();
    virtual void OnFadeoutExpired(); // slot 79 (+0x278)

    const char* GetAttributeString(const char* pszKey); // src: client.dll:0xaf9080
    bool OnCheckFadeout();                              // src: client.dll:0xb65490 (108 B)

    void* m_pPanel;             // +0x08
    void* m_pParentPanel;       // +0x10
    void* m_pEventTarget;       // +0x18
    CUIHandle64 m_hOwner;       // +0x20
    CUIHandle64 m_hTarget;      // +0x28
    void* m_pScriptObject;      // +0x30
    double m_flLastFadeTime;    // +0x38
};
static_assert(offsetof(CContextMenuFadeHelper, m_flLastFadeTime) == 0x38, "CContextMenuFadeHelper::m_flLastFadeTime");

bool DispatchFocusPanelHandle(void* pSelf, CUIHandle64* pHandle); // src: client.dll:0xb69c80 (103 B)

} // namespace panorama
