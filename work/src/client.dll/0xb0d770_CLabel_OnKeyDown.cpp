// src: RTTI (.?AVCLabel@panorama@@; client.dll:0xb0d770, 211 B);
//      imp:tier0.dll!?V_UnicodeLength@@YAHPEBD@Z;
//      uses canonical source2/panorama/iuipanel.h, panel2d.h.
// guess: KeyData_t, member, and helper names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

__declspec(dllimport) int V_UnicodeLength(const char* pStr);

namespace panorama {

struct KeyData_t {
    uint32_t m_nEventType; // +0x00
    int32_t m_nKeyCode;    // +0x04
    uint64_t m_nUnk08;     // +0x08
    uint32_t m_nShift : 2; // +0x10 bits 0..1
    uint32_t m_nAlt : 2;   // +0x10 bits 2..3
    uint32_t m_nCtrl : 2;  // +0x10 bits 4..5
    uint32_t m_nRest : 26;
};

class ILabelTextBuffer {
public:
    virtual void Unk_0() = 0;
    virtual void Unk_1() = 0;
    virtual void Unk_2() = 0;
    virtual const char* GetText() = 0; // slot 3 (+0x18)
};

class CLabel : public CPanel2D {
public:
    bool OnKeyDown(const KeyData_t& code) override; // src: client.dll:0xb0d770 (211 B)
    bool BaseOnKeyDown(const KeyData_t& code);      // src: client.dll:0x074440
    void CopySelection();                           // src: client.dll:0xb0a7c0

    void SetSelection(int32_t nStart, int32_t nEnd) {
        if (m_nSelectionStart != nStart || m_nSelectionEnd != nEnd) {
            m_nSelectionStart = nStart;
            m_nSelectionEnd = nEnd;
            m_bSelectionDirty = true;
            m_pPanel->InvalidatePosition();
        }
    }

    uint64_t m_nUnk20;               // +0x20
    uint64_t m_nUnk28;               // +0x28
    uint64_t m_nUnk30;               // +0x30
    uint64_t m_nUnk38;               // +0x38
    uint64_t m_nUnk40;               // +0x40
    bool m_bSelectionDirty;          // +0x48
    int32_t m_nSelectionStart;       // +0x4c
    int32_t m_nSelectionEnd;         // +0x50
    uint32_t m_nUnk54;               // +0x54
    uint64_t m_nUnk58;               // +0x58
    uint64_t m_nUnk60;               // +0x60
    uint64_t m_nUnk68;               // +0x68
    bool m_bUnk70;                   // +0x70
    bool m_bAllowSelection;          // +0x71
    uint64_t m_nUnk78;               // +0x78
    ILabelTextBuffer* m_pTextBuffer; // +0x80
};
static_assert(offsetof(CLabel, m_bSelectionDirty) == 0x48, "CLabel::m_bSelectionDirty");
static_assert(offsetof(CLabel, m_nSelectionStart) == 0x4c, "CLabel::m_nSelectionStart");
static_assert(offsetof(CLabel, m_nSelectionEnd) == 0x50, "CLabel::m_nSelectionEnd");
static_assert(offsetof(CLabel, m_bAllowSelection) == 0x71, "CLabel::m_bAllowSelection");
static_assert(offsetof(CLabel, m_pTextBuffer) == 0x80, "CLabel::m_pTextBuffer");

bool CLabel::OnKeyDown(const KeyData_t& code) {
    if (!m_bAllowSelection) {
        return BaseOnKeyDown(code);
    }
    switch (code.m_nKeyCode) {
    case 0x0b:
        if (code.m_nShift && !code.m_nAlt && !code.m_nCtrl) {
            SetSelection(0, V_UnicodeLength(m_pTextBuffer->GetText()));
            return true;
        }
        break;
    case 0x0d:
        if (code.m_nShift && !code.m_nAlt && !code.m_nCtrl && m_nSelectionEnd != -1) {
            CopySelection();
            return true;
        }
        break;
    case 0x46:
        if (m_nSelectionEnd != -1) {
            m_nSelectionStart = -1;
            m_nSelectionEnd = -1;
            m_bSelectionDirty = true;
            m_pPanel->InvalidatePosition();
            return true;
        }
        break;
    default:
        break;
    }
    return BaseOnKeyDown(code);
}

} // namespace panorama
