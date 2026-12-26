// src: str "Hovered" @ 0xd48a30 (client.dll:0x1fc180, 54 B)
//      guess - toggles panel class "Hovered" and stores flag in global object +0x84

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

struct GlobalHoverState_1fc180 {
    uint8_t m_Opaque00[0x84]; // +0x00..+0x84 // RULE-EXCEPTION: filler-member, opaque global prefix
    bool m_bHovered;          // +0x84
};
extern GlobalHoverState_1fc180* g_pHoverState_1131c08; // src: client.dll:0x1131c08

class CUIPanel_1fc180 {
public:
    void SetHasClass(const char* pszClass, bool bSet) {
        typedef void (*Fn)(CUIPanel_1fc180*, const char*, bool);
        void** vt = *reinterpret_cast<void***>(this);
        reinterpret_cast<Fn>(vt[0x4e0 / 8])(this, pszClass, bSet);
    }
};

class CPanel2D_1fc180 {
public:
    virtual ~CPanel2D_1fc180();
    CUIPanel_1fc180* m_pPanel; // +0x08

    bool SetHovered(bool bHovered);
};

bool CPanel2D_1fc180::SetHovered(bool bHovered) {
    m_pPanel->SetHasClass("Hovered", bHovered);
    g_pHoverState_1131c08->m_bHovered = bHovered;
    return true;
}
