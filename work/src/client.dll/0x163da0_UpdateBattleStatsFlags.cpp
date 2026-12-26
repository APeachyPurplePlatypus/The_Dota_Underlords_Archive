// src: str "NoBattleStats" / "HasAnyBattleStats" (client.dll @ 0x163da0, 95 B chain)
// Sets two panel flags from the battle-stats presence bit; returns true.
#include <stdint.h>
#include <stddef.h>
#define SLOT(n) virtual void Unk_##n();
class IPanel {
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
    SLOT(150) SLOT(151) SLOT(152) SLOT(153) SLOT(154) SLOT(155)
    virtual void SetFlag(const char* name, bool value);   // +0x4e0
};
struct Stats {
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
    uint8_t m_flag;   // +0x50
};
static_assert(offsetof(Stats, m_flag) == 0x50, "flag");
class CUnk_163da0 {
public:
    uint64_t unk00;   // +0x00
    IPanel* m_pPanel;   // +0x08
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
    Stats* m_pStats;   // +0x68
    bool UpdateBattleStats();
};
static_assert(offsetof(CUnk_163da0, m_pPanel) == 0x08, "panel");
static_assert(offsetof(CUnk_163da0, m_pStats) == 0x68, "stats");
bool CUnk_163da0::UpdateBattleStats() {
    Stats* s = m_pStats;
    if (s) {
        bool b = s->m_flag & 1;
        m_pPanel->SetFlag("NoBattleStats", !b);
        m_pPanel->SetFlag("HasAnyBattleStats", b);
    }
    return true;
}
