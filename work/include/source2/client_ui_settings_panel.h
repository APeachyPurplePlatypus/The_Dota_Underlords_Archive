#pragma once
// CDAC_UI_Settings_Panel and CDAC_UI_SettingsKeyBinder (client.dll): the settings dialog body and one key-binding row.
// src: RTTI .?AVCDAC_UI_Settings_Panel@@ (vtables client.dll:0xd50da8 primary, 0xd50d90 at +0x20; bases
//      panorama::CPanel2D and IVoiceTarget at +0x20), constructor client.dll:0x2059b0
//      (str "file://{resources}/layout/dac_ui_settings_panel.xml"; 22 handler registrations).
//      RTTI .?AVCDAC_UI_SettingsKeyBinder@@ (vtables client.dll:0xd51078 primary, 0xd51068 at +0x20; bases
//      panorama::CPanel2D and IInputHandler at +0x20).
// p6 2026-11-29: new (bases, member functions). p7 2026-11-29: data members of both classes with size assertions
// (Settings_Panel 0x1f0 from the deleting destructor client.dll:0x206640, KeyBinder 0x58 from client.dll:0x2029c0).
// Child ids: constructor client.dll:0x2059b0 (tab contents / tab buttons; that constructor loads the next id before
// it stores the previous result) and the tab-activation handler client.dll:0x207070 (per-tab children).
#include <stddef.h>
#include <stdint.h>
#include "panorama/panel2d.h"
#include "tier1/utlvector.h"
#include "tier1/utlstring.h"
#include "tier1/convar.h"
#include "client_dac_input.h"

namespace panorama {
class CDropDown;
class CLabel;
class CProgressBar;
class CSlottedSlider;
}

// src: RTTI .?AVIVoiceTarget@@ (two slots in the secondary vtable client.dll:0xd50d90)
class IVoiceTarget {
public:
    virtual void Unk_00() = 0; // slot 0 (client.dll:0x8a580 in CDAC_UI_Settings_Panel; shared empty body, purpose unknown)
    virtual void Unk_01() = 0; // slot 1 (client.dll:0x20b210 in CDAC_UI_Settings_Panel; purpose unknown)
};

// src: RTTI .?AVCDAC_UI_SettingsKeyBinder@@; constructor client.dll:0x202840
class CDAC_UI_SettingsKeyBinder : public panorama::CPanel2D, public IInputHandler {
public:
    ~CDAC_UI_SettingsKeyBinder() override; // src: RTTI, deleting destructor client.dll:0x2029c0
    int32_t OnInputEvent(const void* input, int flags) override; // src: RTTI IInputHandler slot 0, client.dll:0x203130
    void EndKeyCapture(); // src: guess - clears m_bCapturing and unregisters input at client.dll:0x203370
    bool OnClearKeybinding();    // src: client.dll:0x202f70 event "DACClearKeybinding"
    void UpdateKeyBindingText(); // src: client.dll:0x202b40; guess: name (looks its binding name up in the key table and formats the key label)

    panorama::CPanel2D* m_pTitle;                 // +0x28 src: child id "title"
    panorama::CPanel2D* m_pValue;                 // +0x30 src: child id "value"
    panorama::CPanel2D* m_pMod;                   // +0x38 src: child id "mod"
    panorama::CPanel2D* m_pBindingLabelContainer; // +0x40 src: child id "BindingLabelContainer"
    const char* m_pchBind;                        // +0x48 guess: name (value of the "bind" layout attribute, client.dll:0x202a20)
    bool m_bCapturing;                            // +0x50 guess: name (UpdateKeyBindingText returns early while set)
    bool m_bCaptureDone;                          // +0x51 guess: name (cleared together with +0x50 by the constructor)
    int m_nCapturedKey;                           // +0x54 guess: name (zeroed by the constructor)
};
static_assert(offsetof(CDAC_UI_SettingsKeyBinder, m_pTitle) == 0x28, "CDAC_UI_SettingsKeyBinder::m_pTitle");
static_assert(sizeof(CDAC_UI_SettingsKeyBinder) == 0x58, "CDAC_UI_SettingsKeyBinder size");

// Child ids of every key-binder row in the settings layout ("SellUnitBinder", "ShopToggleBinder", "Buy1Binder", ...),
// filled by the loaded-handler client.dll:0x207070. guess: name
extern CUtlVector<const char*> g_SettingsKeyBinderIDs; // src: client.dll:0x1148598

// One display mode offered by the resolution drop-down (0x1c bytes; client.dll:0x208b0c compares +4 / +8 with the
// chosen width / height and +0x10 / +0x14 with two further values). guess: type and member names
struct SettingsVideoMode_t {
    int m_nIndex;        // +0x00 guess
    int m_nWidth;        // +0x04
    int m_nHeight;       // +0x08
    int m_nFormat;       // +0x0c guess
    int m_nRefreshNum;   // +0x10 guess
    int m_nRefreshDenom; // +0x14 guess
    int m_nFlags;        // +0x18 guess
};
static_assert(sizeof(SettingsVideoMode_t) == 0x1c, "SettingsVideoMode_t size");

// One sound output device offered by the device drop-down (0x304 bytes; client.dll:0x209857 passes +0x200 as the
// label text and converts +0 with V_UTF16ToUTF8, 0x100 characters). guess: type and member names
struct SettingsSoundDevice_t {
    wchar_t m_wszDeviceID[0x100]; // +0x000
    char m_szFriendlyName[0x100]; // +0x200
    uint16_t m_nUnk300;           // +0x300
    uint8_t m_bDefault : 1;       // +0x302 guess: name; taken when the chosen device is not there (client.dll:0x209960)
};
static_assert(sizeof(SettingsSoundDevice_t) == 0x304, "SettingsSoundDevice_t size");

// src: RTTI .?AVCDAC_UI_Settings_Panel@@
class CDAC_UI_Settings_Panel : public panorama::CPanel2D, public IVoiceTarget {
public:
    CDAC_UI_Settings_Panel(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x2059b0
    virtual void Unk_00() override; // src: client.dll:0x08a580 (IVoiceTarget slot 0)
    virtual void Unk_01() override; // src: client.dll:0x20b210 (IVoiceTarget slot 1)

    // Handlers registered by the constructor (event names from the symbol initialisers).
    // src: client.dll:0x20cc80 event "PageManagerActivatingPage"; guess: the first parameter's name (not used)
    bool OnPageManagerActivatingPage(const panorama::CPanelPtr<panorama::IUIPanel>& hManager, panorama::CPanel2D* pOldPage,
                                     panorama::CPanel2D* pNewPage);
    bool OnSetAudioDefaults();                                                       // src: client.dll:0x207bf0 event "DACSetAudioDefaults"
    bool OnSetVideoDefaults();                                                       // src: client.dll:0x207b20 event "DACSetVideoDefaults"
    bool OnApplyResolutionChoice();                                                  // src: client.dll:0x208890 event "DACApplyResolutionChoice"
    bool OnSetAspectRatio(int nAspect);                                              // src: client.dll:0x208870 event "DACSetAspectRatio"
    bool OnEnableCustomResolution(int nEnable);                                      // src: client.dll:0x207f20 event "DACEnableCustomResolution"
    bool OnEnableCustomGraphics(int nEnable);                                        // src: client.dll:0x207ff0 event "DACEnableCustomGraphics"
    bool OnSliderNotchChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hSlider, int nNotch); // src: client.dll:0x2081e0 event symbol 0x104cf4c
    // Loads cfg/video_defaults_<preset>.txt unless the advanced settings are on. guess: name; the panel is not read.
    bool ApplyVideoPreset(const panorama::CPanelPtr<panorama::IUIPanel>& hSlider, int nPreset); // src: client.dll:0x2082a0
    void Paint() override; // src: RTTI primary slot 3, client.dll:0x20a590
    bool OnOpenMicSettingChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel); // src: client.dll:0x20b220 event "DACOpenMicSettingChanged"
    bool OnSetLowViolence(); // src: client.dll:0x2090b0, job "EventDACSetLowViolence"
    bool OnSetGrass();                                                               // src: client.dll:0x209190 event "DACSetGrass"
    bool OnSetNormalMaps();                                                          // src: client.dll:0x209240 event "DACSetNormalMaps"
    bool OnDumpMemoryStats();                                                        // src: client.dll:0x20c2f0 event "DACDumpMemoryStats"
    bool OnUpdateKeyBindingsText(); // src: client.dll:0x20cd20 (event "DACUpdateKeyBindingsText", symbol 0x10b2310); guess: name

    void ResetSettingsIn(panorama::CPanel2D* pContainer);              // src: client.dll:0x20a5e0; guess: name (walks the children of a tab and resets each setting control)
    void SetChildEnabled(panorama::CPanel2D* pChild, bool bEnabled);   // src: client.dll:0x20a7b0; guess: name
    void UpdateVideoPresetControls();                                  // src: client.dll:0x20a860; guess: name
    void SelectDesktopResolution();                                    // src: client.dll:0x20ab80; guess: name
    void UpdateVideoToggles();                                         // src: client.dll:0x2067e0; guess: name (vsync, grass, normal maps, focus behavior)
    void PopulateSoundDeviceDropDown();                                // src: client.dll:0x209720; guess: name
    void PopulateLanguageDropDown();                                   // src: client.dll:0x206cd0; guess: name
    void UpdateLowViolence();                                          // src: client.dll:0x206960; guess: name
    void UpdateVideoControls(panorama::CPanel2D* pContainer);          // src: client.dll:0x206f40; guess: name
    // src: client.dll:0x2092f0, its profiler scope; guess: the parameters
    void PopulateResolutionDropDown(int nAspect, bool bUnk);
    void SaveSettings();                                               // src: client.dll:0x207c10; guess: name (called at the end of every setter)

    panorama::CPanel2D* m_pHotkeysTabContent;          // +0x28 src: child id "HotkeysTabContent"
    panorama::CPanel2D* m_pControllerTabContent;       // +0x30 guess: name; second entry of the tab table in client.dll:0x207070, never assigned in build 552
    panorama::CPanel2D* m_pVideoTabContent;            // +0x38 src: child id "VideoTabContent"
    panorama::CPanel2D* m_pAudioTabContent;            // +0x40 src: child id "AudioTabContent"
    panorama::CPanel2D* m_pAboutTabContent;            // +0x48 src: child id "AboutTabContent"
    panorama::CPanel2D* m_pSecretTabContent;           // +0x50 src: child id "SecretTabContent"
    panorama::CPanel2D* m_pGameTabContent;             // +0x58 src: child id "GameTabContent"
    panorama::CPanel2D* m_pMobileTabContent;           // +0x60 src: child id "MobileTabContent"
    panorama::CPanel2D* m_pLanguageTabContent;         // +0x68 src: child id "LanguageTabContent"
    panorama::CPanel2D* m_pHotkeysTabButton;           // +0x70 src: child id "HotkeysTabButton"
    panorama::CPanel2D* m_pControllerTabButton;        // +0x78 guess: name; pairs with +0x30, never assigned
    panorama::CPanel2D* m_pVideoTabButton;             // +0x80 src: child id "VideoTabButton"
    panorama::CPanel2D* m_pAudioTabButton;             // +0x88 src: child id "AudioTabButton"
    panorama::CPanel2D* m_pAboutTabButton;             // +0x90 src: child id "AboutTabButton"
    panorama::CPanel2D* m_pBuildVersion;               // +0x98 src: child id "BuildVersion" (sits in the tab-button slot of the secret tab)
    panorama::CPanel2D* m_pGameTabButton;              // +0xa0 src: child id "GameTabButton"
    panorama::CPanel2D* m_pMobileTabButton;            // +0xa8 src: child id "MobileTabButton"
    panorama::CPanel2D* m_pLanguageTabButton;          // +0xb0 src: child id "LanguageTabButton"
    panorama::CPanel2D* m_pCustomVideoResolution;      // +0xb8 src: child id "CustomVideoResolution"
    panorama::CDropDown* m_pResolutionDropDown;        // +0xc0 src: child id "ResolutionDropDown"
    panorama::CPanel2D* m_pAspectButtons[3];           // +0xc8 src: child ids "4x3Button", "16x9Button", "16x10Button"; indexed in client.dll:0x20ac57
    panorama::CDropDown* m_pDisplayModeDropDown;       // +0xe0 src: child id "DisplayModeDropDown"
    panorama::CPanel2D* m_pVSyncToggle;                // +0xe8 src: child id "VSyncToggle"
    panorama::CPanel2D* m_pGrassToggle;                // +0xf0 src: child id "GrassToggle"
    panorama::CPanel2D* m_pNormalMapToggle;            // +0xf8 src: child id "NormalMapToggle"
    panorama::CPanel2D* m_pUseNativeResolution;        // +0x100 src: child id "UseNativeResolution"
    panorama::CPanel2D* m_pUseCustomResolution;        // +0x108 src: child id "UseCustomResolution"
    panorama::CPanel2D* m_pBasicVideo;                 // +0x110 src: child id "BasicVideo"
    panorama::CPanel2D* m_pAdvancedVideo;              // +0x118 src: child id "AdvancedVideo"
    panorama::CPanel2D* m_pUseBasicVideoButton;        // +0x120 src: child id "UseBasicVideoButton"
    panorama::CSlottedSlider* m_pVideoPresetsSlider;   // +0x128 src: child id "VideoPresetsSlider"
    panorama::CPanel2D* m_pUseAdvancedVideoButton;     // +0x130 src: child id "UseAdvancedVideoButton"
    panorama::CPanel2D* m_pFullscreenBrightness;       // +0x138 src: child id "FullscreenBrightness"
    panorama::CPanel2D* m_pRenderSystemCurrent;        // +0x140 src: child id "RenderSystemCurrent"
    panorama::CPanel2D* m_pRenderSystemDropDown;       // +0x148 src: child id "RenderSystemDropDown"
    panorama::CPanel2D* m_pFullscreenFocusBehaviorButton; // +0x150 src: child id "FullscreenFocusBehaviorButton"
    panorama::CLabel* m_pLanguageCurrent;            // +0x158 src: child id "LanguageCurrent"
    panorama::CDropDown* m_pLanguageDropDown;           // +0x160 src: child id "LanguageDropDown"
    panorama::CPanel2D* m_pAudioSettings;              // +0x168 src: child id "AudioSettings"
    panorama::CDropDown* m_pSoundDeviceDropDown;        // +0x170 src: child id "SoundDeviceDropDown"
    panorama::CProgressBar* m_pVoiceLevel;            // +0x178 guess: Paint updates the value at +0x28 and invalidates layout
    panorama::CPanel2D* m_pOpenMicButton;              // +0x180 guess: name; one of the two exclusive panels of "DACOpenMicSettingChanged" (client.dll:0x20b220)
    panorama::CPanel2D* m_pPushToTalkButton;           // +0x188 guess: name; the other one
    panorama::CPanel2D* m_pIOSMuted;                   // +0x190 src: child id "IOSMuted"
    panorama::CPanel2D* m_pLowViolenceCheckbox;        // +0x198 src: child id "LowViolenceCheckbox"
    CUtlVector<SettingsVideoMode_t> m_VideoModes;      // +0x1a0 guess: name
    CUtlVector<SettingsSoundDevice_t> m_SoundDevices;  // +0x1b8 guess: name
    CUtlString m_strSoundDevice;                       // +0x1d0 guess: name (released by the destructor client.dll:0x206680)
    int m_nShaderQuality;                              // +0x1d8 src: str "setting.shaderquality" (constructor)
    int m_nTextureStreamMipBias;                       // +0x1dc src: str "r_texture_stream_mip_bias" (constructor)
    float m_flVoiceLevel;                              // +0x1e0 guess: IVoiceTarget slot 1 writes this float through its +0x20 subobject
    bool m_bApplyingResolution;                        // +0x1e4 guess: name
    bool m_bSupportsWindowed;                          // +0x1e5 guess: name (set to 1 by the constructor)
    bool m_bSupportsCustomResolution;                  // +0x1e6 guess: name (set to 1 by the constructor)
    bool m_bIOSMuted;                                  // +0x1e7 guess: name (set next to the "IOSMuted" child; follows the settings page in 0x20cc80)
    CUtlString m_strRenderSystem;                      // +0x1e8 guess: name (constructor sets "unknown")
};
static_assert(offsetof(CDAC_UI_Settings_Panel, m_pHotkeysTabContent) == 0x28, "CDAC_UI_Settings_Panel::m_pHotkeysTabContent");
static_assert(offsetof(CDAC_UI_Settings_Panel, m_pOpenMicButton) == 0x180, "CDAC_UI_Settings_Panel::m_pOpenMicButton");
static_assert(offsetof(CDAC_UI_Settings_Panel, m_VideoModes) == 0x1a0, "CDAC_UI_Settings_Panel::m_VideoModes");
static_assert(offsetof(CDAC_UI_Settings_Panel, m_strRenderSystem) == 0x1e8, "CDAC_UI_Settings_Panel::m_strRenderSystem");
static_assert(sizeof(CDAC_UI_Settings_Panel) == 0x1f0, "CDAC_UI_Settings_Panel size");
