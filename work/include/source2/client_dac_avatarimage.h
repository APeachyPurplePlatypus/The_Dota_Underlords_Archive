#pragma once
// src: RTTI (.?AVCDAC_UI_AvatarImage@@, .?AVCDAC_UI_UserControl@@,
//            .?AV?$CCallbackImpl@$0BA@@@, .?AVCPanel2D@panorama@@ in client.dll)
//      imp steam_api64.dll!SteamAPI_UnregisterCallback
// Canonical Source 2 CDAC_UI_AvatarImage header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"
#include "steamclientpublic.h"

extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);

template <int32_t N>
class CCallbackImpl {
public:
    virtual void Run(void* pvParam);
    virtual void RunEx(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall);
    virtual int32_t GetCallbackSizeBytes();

    uint8_t m_nCallbackFlags; // +0x08
    int32_t m_iCallback;      // +0x0c

    ~CCallbackImpl() {
        if ((m_nCallbackFlags & 1u) != 0) {
            SteamAPI_UnregisterCallback(this);
        }
    }
};
static_assert(sizeof(CCallbackImpl<16>) == 0x10, "CCallbackImpl<16> size");

struct CDacAvatarCallback : public CCallbackImpl<16> {
    void* m_pObj;   // +0x10
    void* m_pFunc;  // +0x18
};
static_assert(sizeof(CDacAvatarCallback) == 0x20, "CDacAvatarCallback size");

struct CDacAvatarTimer {
    uint8_t m_Opaque00[0x20]; // +0x00..+0x20 // RULE-EXCEPTION: filler-member, opaque timer object (sizeof 0x20)

    ~CDacAvatarTimer();              // src: client.dll:0xb63aa0
    void Cancel();                   // src: client.dll:0xb63aa0
    bool IsActive() const;           // src: client.dll:0xb63af0
    void Start(double flDuration);   // src: client.dll:0xb63b30
};
static_assert(sizeof(CDacAvatarTimer) == 0x20, "CDacAvatarTimer size");

struct CDacAvatarImageSub : public panorama::CPanel2D {
    uint8_t m_Opaque20[0xa8]; // +0x20..+0xc8 // RULE-EXCEPTION: filler-member, opaque CImagePanel state before m_pTexture (+0xc8)
    void* m_pTexture;         // +0xc8

    void SetImage(const char* pszPath); // src: client.dll:0xb07090
};
static_assert(offsetof(CDacAvatarImageSub, m_pTexture) == 0xc8, "CDacAvatarImageSub::m_pTexture");

class IDacAvatarPanelWindow {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56();
    virtual bool IsVisible(); // slot 57 (+0x1c8)
};

class IDacAvatarPanelOps {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026();
    virtual panorama::IUIPanel* GetParent();        // slot 27 (+0xd8)
    virtual IDacAvatarPanelWindow* GetWindow();     // slot 28 (+0xe0)
    virtual void v029();
    virtual bool BIsVisible();                      // slot 30 (+0xf0)
    virtual bool BIsLayoutInvalid();                // slot 31 (+0xf8)
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036();
    virtual void v037(); virtual void v038(); virtual void v039(); virtual void v040(); virtual void v041();
    virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046();
    virtual void v047(); virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056();
    virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060(); virtual void v061();
    virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066();
    virtual void v067(); virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076();
    virtual void v077();
    virtual void MarkLayoutDirty();                 // slot 78 (+0x270)
    virtual void v079(); virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088();
    virtual void v089(); virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093();
    virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098();
    virtual void v099(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108();
    virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113();
    virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118();
    virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128();
    virtual void v129(); virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133();
    virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138();
    virtual void v139(); virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148();
    virtual void v149(); virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153();
    virtual void v154(); virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158();
    virtual void v159(); virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164(); virtual void v165();
    virtual void SetAcceptsInput(bool bAccept);     // slot 166 (+0x530)
};

extern void DacPanel2D_BaseThink(panorama::CPanel2D* pPanel); // src: client.dll:0x074100

// src: RTTI .?AVCDAC_UI_UserControl@@: base of CDAC_UI_AvatarImage, CDAC_UI_Friend, CDAC_UI_UserName and
//      CDAC_UI_UserRichPresence (their RTTI base lists); panel type "DACUserControl", registered without a factory.
//      0x28 bytes: CDAC_UI_UserRichPresence adds no member (factory allocation 0x28, client.dll:0x239ef0).
class CDAC_UI_UserControl : public panorama::CPanel2D {
public:
    // The inline constructor (p12): the derived constructors run the SDK CSteamID zeroing of m_steamID before their own
    // vtable store (CDAC_UI_Friend client.dll:0x141de2).
    CDAC_UI_UserControl(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID) {}
    virtual ~CDAC_UI_UserControl() override {} // the base destructor (panorama::CPanel2D::~CPanel2D, client.dll:0xaf5df0) runs after it

    // guess: name.  Slot 79 (the first virtual after CPanel2D's): stores a changed id and refreshes
    // (CDAC_UI_Friend override client.dll:0x142080).
    virtual bool SetSteamID(const CSteamID& steamID);

    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) override; // vtable slot 26: client.dll:0x2398d0

    CSteamID m_steamID; // +0x20 guess: name (the user the control shows; SDK zeroing constructor)

    IDacAvatarPanelOps* PanelOps() const {
        return static_cast<IDacAvatarPanelOps*>(static_cast<void*>(m_pPanel));
    }
};
static_assert(sizeof(CDAC_UI_UserControl) == 0x28, "CDAC_UI_UserControl size");

class CDAC_UI_AvatarImage : public CDAC_UI_UserControl {
public:
    CDAC_UI_AvatarImage(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x113490
    CDacAvatarCallback m_Callback;    // +0x28..+0x48
    int32_t m_nAvatarHandle;          // +0x48
    bool m_bRequested;                // +0x4c
    bool m_bLoaded;                   // +0x4d
    bool m_bRetryEnabled;             // +0x4e
    uint8_t m_nAlign4F;               // +0x4f
    void* m_pField50;                 // +0x50
    CDacAvatarImageSub* m_pImage;     // +0x58
    CDacAvatarTimer m_TimerA;         // +0x60..+0x80
    CDacAvatarTimer m_TimerB;         // +0x80..+0xa0
    bool m_bDeferLoad;                // +0xa0
    uint8_t m_nAlignA1[3];            // +0xa1..+0xa4
    uint32_t m_nInteractFlags;        // +0xa4

    int32_t QueryAvatarHandle(); // src: client.dll:0x113c60
    void RequestAvatarImage();   // src: client.dll:0x113dc0
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) override; // vtable slot 26: client.dll:0x1139c0

    ~CDAC_UI_AvatarImage() override;
    void OnThink();
    void OnStyleFlagsChanged();
    bool OnImageLoaded(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel); // src: client.dll:0x114060 guess: name
    void OnLayoutChanged();
};
static_assert(offsetof(CDAC_UI_AvatarImage, m_Callback) == 0x28, "CDAC_UI_AvatarImage::m_Callback");
static_assert(offsetof(CDAC_UI_AvatarImage, m_nAvatarHandle) == 0x48, "CDAC_UI_AvatarImage::m_nAvatarHandle");
static_assert(offsetof(CDAC_UI_AvatarImage, m_pImage) == 0x58, "CDAC_UI_AvatarImage::m_pImage");
static_assert(offsetof(CDAC_UI_AvatarImage, m_TimerA) == 0x60, "CDAC_UI_AvatarImage::m_TimerA");
static_assert(offsetof(CDAC_UI_AvatarImage, m_TimerB) == 0x80, "CDAC_UI_AvatarImage::m_TimerB");
static_assert(offsetof(CDAC_UI_AvatarImage, m_nInteractFlags) == 0xa4, "CDAC_UI_AvatarImage::m_nInteractFlags");
static_assert(sizeof(CDAC_UI_AvatarImage) == 0xa8, "CDAC_UI_AvatarImage size");
