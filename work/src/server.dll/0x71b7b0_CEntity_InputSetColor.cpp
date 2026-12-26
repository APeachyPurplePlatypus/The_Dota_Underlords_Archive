// src: disasm (server.dll:0x71b7b0, 119 B)
#define GAME_DLL
#include "source2/networkvar.h"

struct Vec3_71b7b0 {
    float x, y, z;
};

struct Color32_71b7b0 {
    uint8_t r, g, b, a;
};

struct CVariant_71b7b0 {
    void GetVector(Vec3_71b7b0* pOut);
};

struct CInputData_71b7b0 {
    uint64_t m_aPrefix[2];
    CVariant_71b7b0 m_Value;
};

class CSubComp_71b7b0 {
public:
    using ThisClass = CSubComp_71b7b0;
    virtual void v0();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1 (+0x08)

    uint32_t m_aFields[(0x3c - 8) / 4];
    CNetworkVar(uint32_t, m_Color);
};
static_assert(offsetof(CSubComp_71b7b0, m_Color) == 0x3c, "color");

class COwner_71b7b0 {
public:
    void InputSetColor(CInputData_71b7b0* pInput);
    uint64_t m_aEntityState[0x550 / 8];
    CSubComp_71b7b0 m_SubComp;
};
static_assert(offsetof(COwner_71b7b0, m_SubComp) == 0x550, "sub");

void COwner_71b7b0::InputSetColor(CInputData_71b7b0* pInput) {
    Vec3_71b7b0 v;
    pInput->m_Value.GetVector(&v);
    Color32_71b7b0 c;
    c.r = static_cast<uint8_t>(static_cast<int32_t>(v.x));
    c.a = 0xff;
    c.g = static_cast<uint8_t>(static_cast<int32_t>(v.y));
    c.b = static_cast<uint8_t>(static_cast<int32_t>(v.z));
    uint32_t uColor = *reinterpret_cast<uint32_t*>(&c);
    m_SubComp.m_Color = uColor;
}
