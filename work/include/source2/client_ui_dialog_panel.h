#pragma once
// src: RTTI (.?AVCClientUIDialogPanel@@, .?AVCPanel2D@panorama@@ in client.dll:0x249a00)
// Canonical Source 2 CClientUIDialogPanel header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

class IClientUIDialogResource {
public:
    virtual void FireOutput(const char* pchOutput, const char* pchValue); // slot 0 guess: name (called by the two
                                                                          // ClientUI_FireOutput handlers, client.dll:0x249ad0 / 0x249b00)
    virtual void Release(); // slot 1 (+0x08)
};

class IClientUIDialogModalManager {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void SetModalActive(bool bModal); // slot 20 (+0xa0)
    virtual panorama::CPanel2D* GetDialogParent(); // slot 21 (+0xa8) guess: name; client.dll:0x07c430 (parent of the new dialog panel)
};

extern IClientUIDialogModalManager g_ClientUIDialogModalMgr; // src: client.dll:0x10aed30

extern panorama::CPanoramaSymbol g_Event_ClientUI_CloseDialog;   // src: client.dll:0x10a96fc
extern panorama::CPanoramaSymbol g_Event_ClientUI_FireOutput;    // src: client.dll:0x10a9700
extern panorama::CPanoramaSymbol g_Event_ClientUI_FireOutputStr; // src: client.dll:0x10a9704

// src: RTTI .?AVCClientUIDialogPanel@@ (vtable client.dll:0xd56fb0; bases CPanel2D, IUIPanelClient only),
//      constructor 0x249900, factory 0x249870 (0x38 bytes).
class CClientUIDialogPanel : public panorama::CPanel2D {
public:
    CClientUIDialogPanel(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x249900
    ~CClientUIDialogPanel() override;                                           // src: client.dll:0x249a00

    // Handlers registered by the constructor (guess: names from the event names; arguments not declared).
    bool OnCloseDialog();   // src: client.dll:0x249a80 (ClientUI_CloseDialog)
    bool OnFireOutput(const char* pchOutput);                          // src: client.dll:0x249ad0 (ClientUI_FireOutput, one argument)
    bool OnFireOutputStr(const char* pchOutput, const char* pchValue); // src: client.dll:0x249b00 (ClientUI_FireOutputStr, two arguments)

    int32_t m_nDialogID;                    // +0x20 guess: name (-1 by default)
    IClientUIDialogResource* m_pResource;   // +0x28
    bool m_bActive;                         // +0x30
    bool m_bModal;                          // +0x31
};
static_assert(offsetof(CClientUIDialogPanel, m_pResource) == 0x28, "CClientUIDialogPanel::m_pResource");
static_assert(offsetof(CClientUIDialogPanel, m_bActive) == 0x30, "CClientUIDialogPanel::m_bActive");
static_assert(offsetof(CClientUIDialogPanel, m_bModal) == 0x31, "CClientUIDialogPanel::m_bModal");
static_assert(sizeof(CClientUIDialogPanel) == 0x38, "CClientUIDialogPanel size");
