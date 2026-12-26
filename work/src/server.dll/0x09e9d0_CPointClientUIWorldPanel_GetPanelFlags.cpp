// src: RTTI CPointClientUIWorldPanel (server.dll:0x09e9d0, 126 B)
// Recipe: game area, --toolset 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include
#include <stddef.h>
#include <stdint.h>

#define PANEL_VSLOT_ROW(a, b, c, d, e, f, g, h) \
    virtual void V##a(); virtual void V##b(); virtual void V##c(); virtual void V##d(); \
    virtual void V##e(); virtual void V##f(); virtual void V##g(); virtual void V##h();

class IWorldPanelClient {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual int GetFlags(); // +0x90 (slot 18)
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    PANEL_VSLOT_ROW(24, 25, 26, 27, 28, 29, 30, 31)
    PANEL_VSLOT_ROW(32, 33, 34, 35, 36, 37, 38, 39)
    PANEL_VSLOT_ROW(40, 41, 42, 43, 44, 45, 46, 47)
    PANEL_VSLOT_ROW(48, 49, 50, 51, 52, 53, 54, 55)
    PANEL_VSLOT_ROW(56, 57, 58, 59, 60, 61, 62, 63)
    PANEL_VSLOT_ROW(64, 65, 66, 67, 68, 69, 70, 71)
    PANEL_VSLOT_ROW(72, 73, 74, 75, 76, 77, 78, 79)
    PANEL_VSLOT_ROW(80, 81, 82, 83, 84, 85, 86, 87)
    PANEL_VSLOT_ROW(88, 89, 90, 91, 92, 93, 94, 95)
    PANEL_VSLOT_ROW(96, 97, 98, 99, 100, 101, 102, 103)
    PANEL_VSLOT_ROW(104, 105, 106, 107, 108, 109, 110, 111)
    PANEL_VSLOT_ROW(112, 113, 114, 115, 116, 117, 118, 119)
    PANEL_VSLOT_ROW(120, 121, 122, 123, 124, 125, 126, 127)
    PANEL_VSLOT_ROW(128, 129, 130, 131, 132, 133, 134, 135)
    PANEL_VSLOT_ROW(136, 137, 138, 139, 140, 141, 142, 143)
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual bool IsPanelActive(); // +0x498 (slot 147)
};

#undef PANEL_VSLOT_ROW

struct CWorldPanelNode {
    uint64_t m_header[8];         // +0x00..+0x3f // RULE-EXCEPTION: filler-member, opaque panel node prefix
    IWorldPanelClient* m_pClient; // +0x40
};
static_assert(offsetof(CWorldPanelNode, m_pClient) == 0x40, "m_pClient");

struct CWorldPanelHolder {
    uint64_t m_header[9];     // +0x00..+0x47 // RULE-EXCEPTION: filler-member, opaque holder prefix
    CWorldPanelNode* m_pNode; // +0x48
};
static_assert(offsetof(CWorldPanelHolder, m_pNode) == 0x48, "m_pNode");

class CPointClientUIWorldPanel {
public:
    uint64_t m_lead[52];          // +0x000..+0x19f // RULE-EXCEPTION: filler-member, opaque base entity prefix
    CWorldPanelHolder* m_pHolder; // +0x1a0
    uint64_t m_mid[209];          // +0x1a8..+0x82f // RULE-EXCEPTION: filler-member, opaque panel fields
    uint32_t m_nState830;         // +0x830
    bool m_bFlag834;              // +0x834 guess: name; sets sign bit in returned flags

    int GetPanelFlags(); // src: guess - computes combined world panel flags
};
static_assert(offsetof(CPointClientUIWorldPanel, m_pHolder) == 0x1a0, "m_pHolder");
static_assert(offsetof(CPointClientUIWorldPanel, m_bFlag834) == 0x834, "m_bFlag834");

static inline int GetClientFlags(IWorldPanelClient* pClient)
{
    int f = pClient->GetFlags() & 0x8f;
    if (pClient->IsPanelActive())
        f |= 0x80;
    return f;
}

int CPointClientUIWorldPanel::GetPanelFlags()
{
    int nFlags;
    CWorldPanelNode* pNode = m_pHolder->m_pNode;
    if (pNode && pNode->m_pClient) {
        nFlags = GetClientFlags(pNode->m_pClient);
    } else {
        nFlags = 0x80;
    }
    nFlags &= ~1;
    if (m_bFlag834) {
        nFlags |= 0x80000000;
    }
    return nFlags;
}
