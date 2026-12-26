// src: RTTI (.?AVCDAC_UI_AvatarImage@@, .?AVCDAC_UI_UserControl@@, .?AV?$CCallback@VCDAC_UI_AvatarImage@@UPersonaStateChange_t@@$0A@@@)
//      str "AvatarBorderImage", "AvatarImage"
// client.dll:0x113490 (736 B) - CDAC_UI_AvatarImage::CDAC_UI_AvatarImage
#define PANORAMA_GAME_INLINE_NEW
#include <string.h>
#include "include/p5_dac_ui_panels.h"
#include "source2/steamclientpublic.h"

extern "C" __declspec(dllimport) void SteamAPI_RegisterCallback(void* pCallback, int32_t iCallback);
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);

struct PersonaStateChange_t {
    enum { k_iCallback = 304 };
};

template <class T, class P, bool bGameserver = false>
class CCallback {
public:
    virtual void Run(void* pvParam) {
        func_t fn = nullptr;
        memcpy(&fn, &m_pFunc, sizeof(m_pFunc));
        (m_pObj->*fn)(static_cast<P*>(pvParam));
    }
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) {
        (void)bIOFailure;
        (void)hSteamAPICall;
        func_t fn = nullptr;
        memcpy(&fn, &m_pFunc, sizeof(m_pFunc));
        (m_pObj->*fn)(static_cast<P*>(pvParam));
    }
    virtual int32_t GetCallbackSizeBytes() { return static_cast<int32_t>(sizeof(P)); }

    typedef void (T::*func_t)(P*);
    uint8_t m_nCallbackFlags;
    int32_t m_iCallback;
    T* m_pObj;
    void* m_pFunc;

    CCallback(T* pObj, func_t func)
        : m_nCallbackFlags(0)
        , m_iCallback(0)
    {
        Register(pObj, func);
    }
    void Register(T* pObj, func_t func) {
        if (!pObj || !func)
            return;
        memcpy(&m_pFunc, &func, sizeof(m_pFunc));
        m_pObj = pObj;
        SteamAPI_RegisterCallback(this, P::k_iCallback);
    }
    ~CCallback() {
        if ((m_nCallbackFlags & 1u) != 0) {
            SteamAPI_UnregisterCallback(this);
        }
    }
};
static_assert(sizeof(CCallback<class CDAC_UI_AvatarImage, PersonaStateChange_t>) == 0x20, "CCallback size");

struct CPanoramaTimerObj {
    uint8_t m_Opaque00[0x20]; // +0x00..+0x20 // RULE-EXCEPTION: filler-member, opaque timer object (sizeof 0x20)

    CPanoramaTimerObj(const panorama::CUtlAbstractDelegate& del); // src: client.dll:0xb63a70
    ~CPanoramaTimerObj();                                         // src: client.dll:0xb63aa0
};
static_assert(sizeof(CPanoramaTimerObj) == 0x20, "CPanoramaTimerObj size");

class CImagePanel : public panorama::CPanel2D {
public:
    CImagePanel(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xb05fc0
    virtual ~CImagePanel() override;

    void SetScaling(int32_t eScaling); // src: client.dll:0xb09200

    uint8_t m_Opaque20[0xb8]; // +0x20..+0xd8 // RULE-EXCEPTION: filler-member, opaque CImagePanel (sizeof 0xd8)
};
static_assert(sizeof(CImagePanel) == 0xd8, "CImagePanel size");

struct IUIEngineAvatarView {
    bool BIsPanelTypeRegistered(panorama::CPanoramaSymbol symPanelType) {
        using Fn = bool (*)(IUIEngineAvatarView*, panorama::CPanoramaSymbol);
        return (*reinterpret_cast<Fn**>(this))[48](this, symPanelType); // slot 48 (+0x180)
    }
    void RegisterEventHandlerForPanelType(
        panorama::CPanoramaSymbol symEvent,
        panorama::CPanoramaSymbol symPanelType,
        const panorama::CUtlAbstractDelegate* pDelegate,
        bool bUnk) {
        using Fn = void (*)(IUIEngineAvatarView*,
                            panorama::CPanoramaSymbol,
                            panorama::CPanoramaSymbol,
                            const panorama::CUtlAbstractDelegate*,
                            bool);
        (*reinterpret_cast<Fn**>(this))[49](this, symEvent, symPanelType, pDelegate, bUnk); // slot 49 (+0x188)
    }
};

struct IUIPanelAvatarView {
    void AddClass(const char* pszClass) {
        using Fn = void (*)(IUIPanelAvatarView*, const char*);
        (*reinterpret_cast<Fn**>(this))[136](this, pszClass); // slot 136 (+0x440)
    }
    void SetSlotA58(bool bValue) {
        using Fn = void (*)(IUIPanelAvatarView*, bool);
        (*reinterpret_cast<Fn**>(this))[331](this, bValue); // slot 331 (+0xa58)
    }
};

template <class T, typename... Args>
inline void RegisterPanelTypeEvent(
    panorama::CPanoramaSymbol symEvent,
    panorama::CPanoramaSymbol symPanelType,
    bool (T::*pfnHandler)(Args...)) {
    if (g_pUIEngine) {
        panorama::CUtlAbstractDelegate del = panorama::UtlMakeDelegate(static_cast<T*>(nullptr), pfnHandler);
        reinterpret_cast<IUIEngineAvatarView*>(g_pUIEngine)->RegisterEventHandlerForPanelType(
            symEvent, symPanelType, &del, false);
    }
}

extern panorama::CPanoramaSymbol g_Event_Avatar_10b2320;     // src: client.dll:0x10b2320
extern panorama::CPanoramaSymbol g_PanelType_Avatar_10a8a64; // src: client.dll:0x10a8a64
extern panorama::CPanoramaSymbol g_Event_Avatar_104c3a8;     // src: client.dll:0x104c3a8
extern panorama::CPanoramaSymbol g_Event_Avatar_104c1e8;     // src: client.dll:0x104c1e8
extern panorama::CPanoramaSymbol g_Event_Avatar_104c1ec;     // src: client.dll:0x104c1ec

class CDAC_UI_UserControl : public panorama::CPanel2D {
public:
    CDAC_UI_UserControl(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID)
    {
    }
    virtual ~CDAC_UI_UserControl() override {}

    CSteamID m_steamID; // +0x20
};
static_assert(sizeof(CDAC_UI_UserControl) == 0x28, "CDAC_UI_UserControl size");

class CDAC_UI_AvatarImage : public CDAC_UI_UserControl {
public:
    CDAC_UI_AvatarImage(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_AvatarImage() override;

    void OnPersonaStateChanged(PersonaStateChange_t* pParam); // src: client.dll:0x114010
    void RequestAvatarImage();                                // src: client.dll:0x113dc0
    void OnTimerB();                                          // src: client.dll:0x113b40
    bool OnThink();                                           // src: client.dll:0x074430
    bool OnImageLoaded();                                     // src: client.dll:0x114060
    bool OnEvent_114140();                                    // src: client.dll:0x114140
    bool OnEvent_114160();                                    // src: client.dll:0x114160

    CCallback<CDAC_UI_AvatarImage, PersonaStateChange_t> m_Callback; // +0x28..+0x48
    int32_t m_nAvatarHandle;                                                 // +0x48
    bool m_bRequested;                                                       // +0x4c
    bool m_bLoaded;                                                          // +0x4d
    bool m_bRetryEnabled;                                                    // +0x4e
    uint8_t m_nAlign4F;                                                      // +0x4f
    CImagePanel* m_pBorderImage;                                             // +0x50
    CImagePanel* m_pImage;                                                   // +0x58
    CPanoramaTimerObj m_TimerA;                                              // +0x60..+0x80
    CPanoramaTimerObj m_TimerB;                                              // +0x80..+0xa0
    bool m_bDeferLoad;                                                       // +0xa0
    uint8_t m_nAlignA1[3];                                                   // +0xa1..+0xa4
    uint32_t m_nInteractFlags;                                               // +0xa4
};
static_assert(sizeof(CDAC_UI_AvatarImage) == 0xa8, "CDAC_UI_AvatarImage size");

CDAC_UI_AvatarImage::CDAC_UI_AvatarImage(panorama::CPanel2D* pParent, const char* pchPanelID)
    : CDAC_UI_UserControl(pParent, pchPanelID)
    , m_Callback(this, &CDAC_UI_AvatarImage::OnPersonaStateChanged)
    , m_nAvatarHandle(-1)
    , m_bRequested(false)
    , m_bLoaded(false)
    , m_bRetryEnabled(false)
    , m_pBorderImage(nullptr)
    , m_pImage(nullptr)
    , m_TimerA(panorama::UtlMakeDelegate(this, &CDAC_UI_AvatarImage::RequestAvatarImage))
    , m_TimerB(panorama::UtlMakeDelegate(this, &CDAC_UI_AvatarImage::OnTimerB))
    , m_bDeferLoad(false)
    , m_nInteractFlags(0)
{
    m_pBorderImage = new CImagePanel(this, nullptr);
    m_pBorderImage->SetScaling(4);
    m_pImage = new CImagePanel(this, nullptr);
    m_pImage->SetScaling(4);
    reinterpret_cast<IUIPanelAvatarView*>(m_pBorderImage->m_pPanel)->AddClass("AvatarBorderImage");
    reinterpret_cast<IUIPanelAvatarView*>(m_pImage->m_pPanel)->AddClass("AvatarImage");
    reinterpret_cast<IUIPanelAvatarView*>(m_pPanel)->SetSlotA58(true);
    RegisterForUnhandledEvent(g_Event_Avatar_10b2320, this, &CDAC_UI_AvatarImage::OnThink);
    if (!reinterpret_cast<IUIEngineAvatarView*>(g_pUIEngine)->BIsPanelTypeRegistered(g_PanelType_Avatar_10a8a64)) {
        RegisterPanelTypeEvent(g_Event_Avatar_104c3a8, g_PanelType_Avatar_10a8a64, &CDAC_UI_AvatarImage::OnImageLoaded);
        RegisterPanelTypeEvent(g_Event_Avatar_104c1e8, g_PanelType_Avatar_10a8a64, &CDAC_UI_AvatarImage::OnEvent_114140);
        RegisterPanelTypeEvent(g_Event_Avatar_104c1ec, g_PanelType_Avatar_10a8a64, &CDAC_UI_AvatarImage::OnEvent_114160);
    }
}
