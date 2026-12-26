// src: FUN_182500 (client.dll @ 0x182500, 91 B chain)
#include <stdint.h>
#include <stddef.h>

#define SLOT(n) virtual void Slot##n();
#define S10(b) SLOT(b##0) SLOT(b##1) SLOT(b##2) SLOT(b##3) SLOT(b##4) SLOT(b##5) SLOT(b##6) SLOT(b##7) SLOT(b##8) SLOT(b##9)
class IResult {
public:
    S10(0) S10(1) S10(2) S10(3) S10(4)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56)
    virtual bool IsSomething();     // +0x1c8
};
class IProvider {
public:
    S10(0) S10(1)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27)
    virtual IResult* GetSomething();   // +0xe0
};
extern int g_nSomeState;            // rva 0x115a34c

class CUnk_182500 {
public:
    uint64_t unk00;   // +0x00
    IProvider* m_pProvider;   // +0x08
    uint64_t unk10;   // +0x10
    uint64_t unk18;   // +0x18
    uint64_t unk20;   // +0x20
    uint64_t unk28;   // +0x28
    uint64_t unk30;   // +0x30
    uint64_t unk38;   // +0x38
    uint64_t unk40;   // +0x40
    uint64_t unk48;   // +0x48
    uint64_t unk50;   // +0x50
    uint64_t unk58;   // +0x58
    uint64_t unk60;   // +0x60
    uint32_t unk68;   // +0x68
    uint8_t unk6c;   // +0x6c
    uint8_t m_6d;   // +0x6d
    bool Method();
    void SomeMethod();              // rva 0x17c250
};

bool CUnk_182500::Method()
{
    IResult* a = (m_pProvider)->GetSomething();
    if (a->IsSomething())
        return false;
    if (m_6d != 0)
        return false;
    int saved = g_nSomeState;
    g_nSomeState = 0;
    SomeMethod();
    g_nSomeState = saved;
    return false;
}
static_assert(offsetof(CUnk_182500, m_pProvider) == 0x08, "prov");
static_assert(offsetof(CUnk_182500, m_6d) == 0x6d, "m_6d");
