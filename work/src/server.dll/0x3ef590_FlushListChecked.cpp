// src: FUN_3ef590 (server.dll @ 0x3ef590, 103 B chain)
// Walk the manager list (head at +0x218, next at +0x58); for each node whose
// data virtual slot 151 returns true, call Helper with the other-global field.
#include <stdint.h>
#include <stddef.h>
#define SLOT(n) virtual void Unk_##n();
struct Node {
    void* m_data;   // +0x00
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
    Node* m_next;   // +0x58
};
static_assert(offsetof(Node, m_next) == 0x58, "next");
class Data {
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
    SLOT(100) SLOT(101) SLOT(102) SLOT(103) SLOT(104) SLOT(105) SLOT(106) SLOT(107) SLOT(108) SLOT(109)
    SLOT(110) SLOT(111) SLOT(112) SLOT(113) SLOT(114) SLOT(115) SLOT(116) SLOT(117) SLOT(118) SLOT(119)
    SLOT(120) SLOT(121) SLOT(122) SLOT(123) SLOT(124) SLOT(125) SLOT(126) SLOT(127) SLOT(128) SLOT(129)
    SLOT(130) SLOT(131) SLOT(132) SLOT(133) SLOT(134) SLOT(135) SLOT(136) SLOT(137) SLOT(138) SLOT(139)
    SLOT(140) SLOT(141) SLOT(142) SLOT(143) SLOT(144) SLOT(145) SLOT(146) SLOT(147) SLOT(148) SLOT(149)
    SLOT(150)
    virtual bool Unk_151();   // +0x4b8
};
class Manager {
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
    Node* m_head;   // +0x218
};
static_assert(offsetof(Manager, m_head) == 0x218, "head");
struct Other {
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
    uint64_t m_field;   // +0x220
};
static_assert(offsetof(Other, m_field) == 0x220, "field");
extern Manager* g_pMgr;   // rva 0x12538a0
extern Other* g_pOther;   // rva 0x125e678
extern void Helper(Other* o, uint64_t* field, void* data, uint64_t flag);  // rva 0x3ebf40
void Flush() {
    for (Node* n = g_pMgr->m_head; n; n = n->m_next) {
        Data* d = (Data*)n->m_data;
        if (d->Unk_151()) {
            Other* o = g_pOther;
            Helper(o, &o->m_field, d, 0x4000000000ULL);
        }
    }
}
