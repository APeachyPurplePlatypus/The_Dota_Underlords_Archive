// src: FUN_23af90 (client.dll @ 0x23af90, 64 B chain)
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
extern void* Helper_23a5c0();       // rva 0x23a5c0

class CUnk_23af90 {
public:
    uint64_t unk00;   // +0x00
    uint64_t unk08;   // +0x08
    uint64_t unk10;   // +0x10
    uint64_t unk18;   // +0x18
    uint16_t unk20;   // +0x20
    uint8_t m_22;     // +0x22
    bool Method();
};

bool CUnk_23af90::Method()
{
    if (m_22) {
        IManager* mgr = g_pManager;
        mgr->Notify(Helper_23a5c0());
    }
    return true;
}
static_assert(offsetof(CUnk_23af90, m_22) == 0x22, "m_22");
