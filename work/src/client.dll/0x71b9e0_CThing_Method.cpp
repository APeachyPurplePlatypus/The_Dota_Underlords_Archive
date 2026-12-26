// src: FUN_71b9e0 (client.dll @ 0x71b9e0, 93 B chain; twins 0x71ba40/0x71baa0)
#include <stdint.h>
#include <stddef.h>

struct Encoder {
    float min;    // +0x00
    float max;    // +0x04
};
extern "C" __declspec(dllimport) Encoder* GetQuantizedFloatEncoderByIndex(int idx);

struct V {
    float m_val;      // +0x00
    uint32_t unk04;   // +0x04
    uint64_t unk08;   // +0x08
    uint64_t unk10;   // +0x10
    uint64_t unk18;   // +0x18
    uint64_t unk20;   // +0x20
    int m_28;         // +0x28
    int m_2c;         // +0x2c
};
struct O {
    uint64_t unk00;   // +0x00
    uint64_t unk08;   // +0x08
    uint64_t unk10;   // +0x10
    uint64_t unk18;   // +0x18
    uint64_t unk20;   // +0x20
    uint64_t unk28;   // +0x28
    uint64_t unk30;   // +0x30
    uint64_t unk38;   // +0x38
    uint64_t unk40;   // +0x40
    uint64_t unk48;   // +0x48
    float m_50;       // +0x50
    uint32_t unk54;   // +0x54
    uint64_t unk58;   // +0x58
    uint16_t m_60;    // +0x60
};
class CUnk_71b9e0 {
public:
    uint64_t unk00;   // +0x00
    O* m_o;           // +0x08
    int Method(void* a, V* v);
};
static_assert(offsetof(V, m_28) == 0x28, "v28");
static_assert(offsetof(V, m_2c) == 0x2c, "v2c");
static_assert(offsetof(O, m_50) == 0x50, "o50");
static_assert(offsetof(O, m_60) == 0x60, "o60");
static_assert(offsetof(CUnk_71b9e0, m_o) == 0x08, "o");

int CUnk_71b9e0::Method(void* a, V* v)
{
    if (v->m_2c != 3)
        return 0;
    if (v->m_28 != 1)
        return 0;
    O* o = m_o;
    Encoder* e = GetQuantizedFloatEncoderByIndex(o->m_60);
    float val = v->m_val;
    float result;
    if (val > e->max)
        result = e->max;
    else
        result = (e->min > val) ? e->min : val;
    o->m_50 = result;
    return 1;
}