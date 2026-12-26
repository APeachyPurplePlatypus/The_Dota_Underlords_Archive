// src: FUN_925a90 (server.dll @ 0x925a90, 108 B chain)
// Walk member_0x38 -> +8 -> Virt9 -> +0x250, gate on Virt12>0, Virt14(0),
// then tail-call the result virtual slot 101 with 0. Each step null-checked.
#include <stdint.h>
#include <stddef.h>
#define SLOT(n) virtual void Unk_##n();
class E {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59)
    SLOT(60) SLOT(61) SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69)
    SLOT(70) SLOT(71) SLOT(72) SLOT(73) SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOT(80) SLOT(81) SLOT(82) SLOT(83) SLOT(84) SLOT(85) SLOT(86) SLOT(87) SLOT(88) SLOT(89)
    SLOT(90) SLOT(91) SLOT(92) SLOT(93) SLOT(94) SLOT(95) SLOT(96) SLOT(97) SLOT(98) SLOT(99)
    SLOT(100)
    virtual void Unk_101(int x);   // +0x328
};
class D {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11)
    virtual int Unk_12();    // +0x60
    SLOT(13)
    virtual E* Unk_14(int x);   // +0x70
};
class C2 {
public:
    uint64_t unk000;   // +0x000
    uint64_t unk008;   // +0x008
    uint64_t unk010;   // +0x010
    uint64_t unk018;   // +0x018
    uint64_t unk020;   // +0x020
    uint64_t unk028;   // +0x028
    uint64_t unk030;   // +0x030
    uint64_t unk038;   // +0x038
    uint64_t unk040;   // +0x040
    uint64_t unk048;   // +0x048
    uint64_t unk050;   // +0x050
    uint64_t unk058;   // +0x058
    uint64_t unk060;   // +0x060
    uint64_t unk068;   // +0x068
    uint64_t unk070;   // +0x070
    uint64_t unk078;   // +0x078
    uint64_t unk080;   // +0x080
    uint64_t unk088;   // +0x088
    uint64_t unk090;   // +0x090
    uint64_t unk098;   // +0x098
    uint64_t unk0a0;   // +0x0a0
    uint64_t unk0a8;   // +0x0a8
    uint64_t unk0b0;   // +0x0b0
    uint64_t unk0b8;   // +0x0b8
    uint64_t unk0c0;   // +0x0c0
    uint64_t unk0c8;   // +0x0c8
    uint64_t unk0d0;   // +0x0d0
    uint64_t unk0d8;   // +0x0d8
    uint64_t unk0e0;   // +0x0e0
    uint64_t unk0e8;   // +0x0e8
    uint64_t unk0f0;   // +0x0f0
    uint64_t unk0f8;   // +0x0f8
    uint64_t unk100;   // +0x100
    uint64_t unk108;   // +0x108
    uint64_t unk110;   // +0x110
    uint64_t unk118;   // +0x118
    uint64_t unk120;   // +0x120
    uint64_t unk128;   // +0x128
    uint64_t unk130;   // +0x130
    uint64_t unk138;   // +0x138
    uint64_t unk140;   // +0x140
    uint64_t unk148;   // +0x148
    uint64_t unk150;   // +0x150
    uint64_t unk158;   // +0x158
    uint64_t unk160;   // +0x160
    uint64_t unk168;   // +0x168
    uint64_t unk170;   // +0x170
    uint64_t unk178;   // +0x178
    uint64_t unk180;   // +0x180
    uint64_t unk188;   // +0x188
    uint64_t unk190;   // +0x190
    uint64_t unk198;   // +0x198
    uint64_t unk1a0;   // +0x1a0
    uint64_t unk1a8;   // +0x1a8
    uint64_t unk1b0;   // +0x1b0
    uint64_t unk1b8;   // +0x1b8
    uint64_t unk1c0;   // +0x1c0
    uint64_t unk1c8;   // +0x1c8
    uint64_t unk1d0;   // +0x1d0
    uint64_t unk1d8;   // +0x1d8
    uint64_t unk1e0;   // +0x1e0
    uint64_t unk1e8;   // +0x1e8
    uint64_t unk1f0;   // +0x1f0
    uint64_t unk1f8;   // +0x1f8
    uint64_t unk200;   // +0x200
    uint64_t unk208;   // +0x208
    uint64_t unk210;   // +0x210
    uint64_t unk218;   // +0x218
    uint64_t unk220;   // +0x220
    uint64_t unk228;   // +0x228
    uint64_t unk230;   // +0x230
    uint64_t unk238;   // +0x238
    uint64_t unk240;   // +0x240
    uint64_t unk248;   // +0x248
    D* m_pD;   // +0x250
};
static_assert(offsetof(C2, m_pD) == 0x250, "D");
class B {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8)
    virtual C2* Unk_9();   // +0x48
};
class A {
public:
    uint64_t unk00;   // +0x00
    B* m_pB;   // +0x08
};
static_assert(offsetof(A, m_pB) == 0x08, "B");
class CUnk_925a90 {
public:
    uint64_t unk000;   // +0x000
    uint64_t unk008;   // +0x008
    uint64_t unk010;   // +0x010
    uint64_t unk018;   // +0x018
    uint64_t unk020;   // +0x020
    uint64_t unk028;   // +0x028
    uint64_t unk030;   // +0x030
    A* m_pA;   // +0x38
    void Method();
};
static_assert(offsetof(CUnk_925a90, m_pA) == 0x38, "A");
void CUnk_925a90::Method() {
    A* a = m_pA;
    if (!a) return;
    C2* c = a->m_pB->Unk_9();
    if (!c) return;
    D* d = c->m_pD;
    if (!d) return;
    if (d->Unk_12() <= 0) return;
    E* e = d->Unk_14(0);
    if (!e) return;
    e->Unk_101(0);
}
