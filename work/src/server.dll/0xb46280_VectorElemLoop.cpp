// src: FUN_b46280 (server.dll @ 0xb46280, 123 B chain)
// Loop over m_arr_0x288 (count m_count_0x280): copy the 16-byte Vector arg
// into an aligned stack local via memcpy, call elem virtual slot 3(&local, flag).
// Vector is alignas(16); caching the element before the memcpy matches scheduling.
#include <stdint.h>
#include <stddef.h>
#include <string.h>
class alignas(16) Vector { public: float x, y, z, w; };
static_assert(sizeof(Vector) == 0x10, "vector");
class Elem {
public:
    virtual void Unk_0();
    virtual void Unk_1();
    virtual void Unk_2();
    virtual void Unk_3(Vector* v, int flag);   // +0x18
};
class CUnk_b46280 {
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
    int m_count;      // +0x280
    Elem** m_arr;     // +0x288
    void Method(Vector* vec, int flag);
};
static_assert(offsetof(CUnk_b46280, m_count) == 0x280, "count");
static_assert(offsetof(CUnk_b46280, m_arr) == 0x288, "arr");
void CUnk_b46280::Method(Vector* vec, int flag) {
    for (int i = 0; i < m_count; i++) {
        Elem* e = m_arr[i];
        Vector local;
        memcpy(&local, vec, sizeof(Vector));
        e->Unk_3(&local, flag);
    }
}
