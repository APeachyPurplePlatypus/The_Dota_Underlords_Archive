// src: FUN_16ac20 (client.dll @ 0x16ac20, 77 B chain)
#include <stdint.h>
#include <stddef.h>

#define SLOT(n) virtual void Slot##n();
class IManager {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    virtual void Notify(void* p);   // +0x190
};
extern IManager* g_pManager;        // rva 0x1121670
extern int* g_pSomeGlobal;          // rva 0x1149a78
class CUnk_16ac20 {
public:
    uint64_t unk00;   // +0x00
    uint64_t unk08;   // +0x08
    uint64_t unk10;   // +0x10
    uint64_t unk18;   // +0x18
    int m_20;         // +0x20
    uint64_t unk28;   // +0x28
    uint64_t unk30;   // +0x30
    uint64_t unk38;   // +0x38
    uint64_t unk40;   // +0x40
    uint64_t unk48;   // +0x48
    uint64_t unk50;   // +0x50
    uint32_t unk58;   // +0x58
    int m_5c;         // +0x5c
    bool Method();
    void* Helper_168db0(int a, int b);   // rva 0x168db0
};

bool CUnk_16ac20::Method()
{
    if (*g_pSomeGlobal == 0) {
        IManager* mgr = g_pManager;
        mgr->Notify(Helper_168db0(m_20, m_5c));
    }
    return true;
}
static_assert(offsetof(CUnk_16ac20, m_20) == 0x20, "m_20");
static_assert(offsetof(CUnk_16ac20, m_5c) == 0x5c, "m_5c");
