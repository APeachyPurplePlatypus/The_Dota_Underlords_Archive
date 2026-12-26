// src: str "Show" @ 0xd2dffc (client.dll:0x15b4a0, 54 B)
//      guess - sets panel class "Show" when float matches target int field

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

class CUIPanel_15b4a0 {
public:
    void AddClass(const char* pszClass) {
        typedef void (*Fn)(CUIPanel_15b4a0*, const char*);
        void** vt = *reinterpret_cast<void***>(this);
        reinterpret_cast<Fn>(vt[0x460 / 8])(this, pszClass);
    }
};

class CPanel2D_15b4a0 {
public:
    virtual ~CPanel2D_15b4a0();
    CUIPanel_15b4a0* m_pPanel; // +0x08
};

class CShowOnMatch_15b4a0 {
public:
    uint8_t m_Opaque00[0x118]; // +0x00..+0x118 // RULE-EXCEPTION: filler-member, opaque prefix
    CPanel2D_15b4a0* m_pTarget; // +0x118
    int32_t m_nMatchValue;      // +0x120

    bool OnValueChanged(float flValue);
};
static_assert(offsetof(CShowOnMatch_15b4a0, m_pTarget) == 0x118, "m_pTarget offset");
static_assert(offsetof(CShowOnMatch_15b4a0, m_nMatchValue) == 0x120, "m_nMatchValue offset");

bool CShowOnMatch_15b4a0::OnValueChanged(float flValue) {
    if (flValue == static_cast<float>(m_nMatchValue)) {
        m_pTarget->m_pPanel->AddClass("Show");
    }
    return true;
}
