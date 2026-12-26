// src: RTTI (.?AVCSlottedSlider@panorama@@, vtable client.dll:0xcd2ca0, client.dll:0xb74400, 140 B)
// guess: function name (CreateSlottedSlider) and member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include <stddef.h>
#include <stdint.h>

void* operator new(size_t nSize); // src: client.dll:0x8d90d0 (panorama.lib)

namespace panorama {

class IUIPanel {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual IUIPanel* GetPanel(); // +0x38
};

class CSlider {
public:
    CSlider(IUIPanel* pParent, const char* pchID); // src: client.dll:0xb73380
    virtual ~CSlider();

    IUIPanel* m_pUIPanel; // +0x08
    uint64_t m_hPanel;    // +0x10
    uint64_t m_nUnk18;    // +0x18
    uint64_t m_nUnk20;    // +0x20
    uint64_t m_nUnk28;    // +0x28
    uint64_t m_nUnk30;    // +0x30
    uint64_t m_nUnk38;    // +0x38
    uint64_t m_nUnk40;    // +0x40
    uint64_t m_nUnk48;    // +0x48
    uint64_t m_nUnk50;    // +0x50
    uint64_t m_nUnk58;    // +0x58
    uint64_t m_nUnk60;    // +0x60
    uint64_t m_nUnk68;    // +0x68
};

class CSlottedSlider : public CSlider {
public:
    int32_t m_nUnk70;     // +0x70
    uint32_t m_nUnk74;    // +0x74
    uint32_t m_nUnk78;    // +0x78
    uint32_t m_nPad7C;    // +0x7c
    uint64_t m_nUnk80;    // +0x80
    uint64_t m_nUnk88;    // +0x88

    CSlottedSlider(IUIPanel* pParent, const char* pchID)
        : CSlider(pParent, pchID) {
        m_nUnk74 = 0;
        m_nUnk78 = 0;
        m_nUnk80 = 0;
        m_nUnk88 = 0;
        m_nUnk70 = 0;
    }
};
static_assert(sizeof(CSlottedSlider) == 0x90, "CSlottedSlider size");

CSlottedSlider* CreateSlottedSlider(const char* pchID, IUIPanel* pParent) {
    return new CSlottedSlider(pParent ? pParent->GetPanel() : nullptr, pchID);
}

} // namespace panorama
