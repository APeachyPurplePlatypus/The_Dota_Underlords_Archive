// src: FUN_bb6020 (client.dll @ 0xbb6020, 111 B chain)
// Loop over m_arr_0x4c8 (count m_count_0x4c0) calling elem virtual slot 68
// with 0, then reset the count to 0.
#include <stdint.h>
#include <stddef.h>
#define SLOT(n) virtual void Unk_##n();
class Elem {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59)
    SLOT(60) SLOT(61) SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67)
    virtual void Unk_68(int x);   // +0x220
};
class CUnk_bb6020 {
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
    uint64_t unk250;   // +0x250
    uint64_t unk258;   // +0x258
    uint64_t unk260;   // +0x260
    uint64_t unk268;   // +0x268
    uint64_t unk270;   // +0x270
    uint64_t unk278;   // +0x278
    uint64_t unk280;   // +0x280
    uint64_t unk288;   // +0x288
    uint64_t unk290;   // +0x290
    uint64_t unk298;   // +0x298
    uint64_t unk2a0;   // +0x2a0
    uint64_t unk2a8;   // +0x2a8
    uint64_t unk2b0;   // +0x2b0
    uint64_t unk2b8;   // +0x2b8
    uint64_t unk2c0;   // +0x2c0
    uint64_t unk2c8;   // +0x2c8
    uint64_t unk2d0;   // +0x2d0
    uint64_t unk2d8;   // +0x2d8
    uint64_t unk2e0;   // +0x2e0
    uint64_t unk2e8;   // +0x2e8
    uint64_t unk2f0;   // +0x2f0
    uint64_t unk2f8;   // +0x2f8
    uint64_t unk300;   // +0x300
    uint64_t unk308;   // +0x308
    uint64_t unk310;   // +0x310
    uint64_t unk318;   // +0x318
    uint64_t unk320;   // +0x320
    uint64_t unk328;   // +0x328
    uint64_t unk330;   // +0x330
    uint64_t unk338;   // +0x338
    uint64_t unk340;   // +0x340
    uint64_t unk348;   // +0x348
    uint64_t unk350;   // +0x350
    uint64_t unk358;   // +0x358
    uint64_t unk360;   // +0x360
    uint64_t unk368;   // +0x368
    uint64_t unk370;   // +0x370
    uint64_t unk378;   // +0x378
    uint64_t unk380;   // +0x380
    uint64_t unk388;   // +0x388
    uint64_t unk390;   // +0x390
    uint64_t unk398;   // +0x398
    uint64_t unk3a0;   // +0x3a0
    uint64_t unk3a8;   // +0x3a8
    uint64_t unk3b0;   // +0x3b0
    uint64_t unk3b8;   // +0x3b8
    uint64_t unk3c0;   // +0x3c0
    uint64_t unk3c8;   // +0x3c8
    uint64_t unk3d0;   // +0x3d0
    uint64_t unk3d8;   // +0x3d8
    uint64_t unk3e0;   // +0x3e0
    uint64_t unk3e8;   // +0x3e8
    uint64_t unk3f0;   // +0x3f0
    uint64_t unk3f8;   // +0x3f8
    uint64_t unk400;   // +0x400
    uint64_t unk408;   // +0x408
    uint64_t unk410;   // +0x410
    uint64_t unk418;   // +0x418
    uint64_t unk420;   // +0x420
    uint64_t unk428;   // +0x428
    uint64_t unk430;   // +0x430
    uint64_t unk438;   // +0x438
    uint64_t unk440;   // +0x440
    uint64_t unk448;   // +0x448
    uint64_t unk450;   // +0x450
    uint64_t unk458;   // +0x458
    uint64_t unk460;   // +0x460
    uint64_t unk468;   // +0x468
    uint64_t unk470;   // +0x470
    uint64_t unk478;   // +0x478
    uint64_t unk480;   // +0x480
    uint64_t unk488;   // +0x488
    uint64_t unk490;   // +0x490
    uint64_t unk498;   // +0x498
    uint64_t unk4a0;   // +0x4a0
    uint64_t unk4a8;   // +0x4a8
    uint64_t unk4b0;   // +0x4b0
    uint64_t unk4b8;   // +0x4b8
    int m_count;      // +0x4c0
    Elem** m_arr;     // +0x4c8
    void Method();
};
static_assert(offsetof(CUnk_bb6020, m_count) == 0x4c0, "count");
static_assert(offsetof(CUnk_bb6020, m_arr) == 0x4c8, "arr");
void CUnk_bb6020::Method() {
    for (int i = 0; i < m_count; i++) {
        m_arr[i]->Unk_68(0);
    }
    m_count = 0;
}
