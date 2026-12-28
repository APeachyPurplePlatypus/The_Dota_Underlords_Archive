#pragma once
// panorama::CDebugStyleBlock, one rule of the style page of the panel debugger (panorama.lib inside client.dll).
// src: RTTI .?AVCDebugStyleBlock@panorama@@, .?AVIInputCapture@panorama@@, .?AVCDefaultInputCapture@panorama@@;
//      str "file://{resources}/layout/debugstyleblock.xml", "Selector", "PropertySection"; the constructor client.dll:0xb91790
//      registers the four handlers for the events "TextEntrySubmit", "TextEntryUpdate", "Activated" and "InputFocusLost".
//      guess: names of the handlers (On + event name) and of the data members.
#include "iuiengine.h"
#include "iuipanel.h"
#include "panel2d.h"
#include "panelptr.h"

template <int SIZE_BUF, bool QUIET_TRUNCATION> class CFmtStrN;

namespace panorama {

// The list of suggestions below a text entry of the panel debugger. src: RTTI .?AVCDebugAutoComplete@panorama@@ (vtable
// client.dll:0xcd6190; sizeof 0x30 from the new expressions in 0xb96340).
class CDebugAutoComplete : public CPanel2D {
public:
    CDebugAutoComplete(CPanel2D* pTextEntry, const char* pchPanelID); // src: client.dll:0xb8ce40
    bool EventInputFocusSet(const CPanelPtr<IUIPanel>& hPanel);       // src: client.dll:0xb8d010 guess: name
    void ShowNameSuggestions();                                       // src: client.dll:0xb8d560 guess: name
    void ShowValueSuggestions(const char* pchPropertyName);           // src: client.dll:0xb8d960 guess: name

    CPanelPtr<CPanel2D> m_hTargetPanel; // +0x20
    bool m_bClosing;                    // +0x28
};
static_assert(sizeof(CDebugAutoComplete) == 0x30, "CDebugAutoComplete size");

class IInputCapture {
public:
    virtual ~IInputCapture();
};

class CDefaultInputCapture : public IInputCapture {
public:
    CDefaultInputCapture() {}
    ~CDefaultInputCapture() override;
};

// The place in a style file where the rule stands. guess: name
struct StyleRuleLocation_t {
    CPanoramaSymbol m_symFile;  // +0x00
    CPanoramaSymbol m_symUnk02; // +0x02
    int32_t m_nUnk04;           // +0x04 given to IUILayoutFile::BReplaceDefines
    StyleRuleLocation_t() {
        m_symFile.m_nId = 0xffff;
        m_symUnk02.m_nId = 0xffff;
    }
};

// The property rows that show an error (CUtlVector layout; the constructor writes the four members).
struct DebugPropVec {
    int32_t m_nSize;
    int32_t m_nPad;
    CPanel2D** m_pMemory;
    int32_t m_nAlloc;
    int32_t m_nGrow;
    DebugPropVec() : m_nSize(0), m_pMemory(nullptr), m_nAlloc(0), m_nGrow(0) {}
};

class CDebugStyleBlock : public CPanel2D, public CDefaultInputCapture {
public:
    CDebugStyleBlock(CPanel2D* pParent, const char* pchPanelID);
    ~CDebugStyleBlock() override;

    void* AdjustDelegateThis(); // src: guess - client.dll:0x074420
    bool OnTextEntrySubmit(const CPanelPtr<IUIPanel>& hPanel, const char* pchText); // client.dll:0xb96730
    bool OnTextEntryUpdate(const CPanelPtr<IUIPanel>& hPanel);                      // client.dll:0xb96340
    bool OnActivated(const CPanelPtr<IUIPanel>& hPanel);                            // client.dll:0xb96160
    bool OnInputFocusLost(const CPanelPtr<IUIPanel>& hPanel);                       // client.dll:0xb95e00
    // Applies the name and the value typed into a property row, or shows "Invalid property name" / "Invalid property value".
    bool CommitPropertyRow(CPanel2D* pPropRow); // client.dll:0xb98c20 guess: name

    CPanel2D* CreatePropertyRow(const char* pchName, const char* pchValue); // client.dll:0xb95080
    CPanel2D* InsertPropertyRow(CPanel2D* pBefore);                         // client.dll:0xb94fc0 guess: name
    void DeletePropertyRow(CPanel2D* pPropRow);                             // client.dll:0xb95910 guess: name
    void UnregisterRowInputCapture(CPanel2D* pPropRow);                     // client.dll:0xb98560
    void AddPropertyError(CPanel2D* pPropRow, const char* pchError);        // client.dll:0xb98670
    void SetPropertyHelpTooltip(CPanel2D* pPropRow, const char* pchHelp);   // client.dll:0xb98860 guess: name
    void RemovePropertyError(CPanel2D* pPropRow);                           // client.dll:0xb94ba0 guess: name
    void WriteStyleText(CFmtStrN<8192, false>* pBuf);                       // client.dll:0xb96c40 guess: name

    StyleRuleLocation_t m_Location; // +0x28 guess: name
    int32_t m_nField30;             // +0x30
    bool m_bRowsChanged;            // +0x34 set when a row is added or deleted; CommitPropertyRow does nothing without it
    CPanelPtr<CDebugAutoComplete> m_hNameSuggestions;  // +0x38
    CPanelPtr<CDebugAutoComplete> m_hValueSuggestions; // +0x40
    DebugPropVec m_vecErrorRows;    // +0x48
    CPanel2D* m_pSelector;          // +0x60
    CPanel2D* m_pPropertySection;   // +0x68
};
static_assert(sizeof(CDebugStyleBlock) == 0x70, "CDebugStyleBlock size");

} // namespace panorama
