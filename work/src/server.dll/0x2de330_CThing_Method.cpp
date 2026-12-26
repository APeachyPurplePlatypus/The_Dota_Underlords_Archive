// src: FUN_2de330 (server.dll @ 0x2de330, 92 B chain)
#include <stdint.h>
#include <stddef.h>

class CUnk_2de330 {
public:
    char* m_buf;      // +0x00
    uint64_t unk08;   // +0x08
    uint32_t unk10;   // +0x10
    int m_14;         // +0x14
    uint8_t unk18;    // +0x18
    uint8_t m_19;     // +0x19
    uint16_t unk1a;   // +0x1a
    int m_1c;         // +0x1c
    uint32_t unk20;   // +0x20
    int m_24;         // +0x24
    void Method();
    bool Method1(int n);    // rva 0xbeaee0
    void Method2();         // rva 0xbeac70
};

void CUnk_2de330::Method()
{
    if (m_19 & 0x10)
        return;
    for (int i = m_1c - 1; i >= 0; i--) {
        if (Method1(1)) {
            char* buf = m_buf;
            int idx = m_14 - m_24;
            buf[idx] = 9;
            (m_14)++;
            Method2();
        }
    }
}
static_assert(offsetof(CUnk_2de330, m_14) == 0x14, "m_14");
static_assert(offsetof(CUnk_2de330, m_19) == 0x19, "m_19");
static_assert(offsetof(CUnk_2de330, m_1c) == 0x1c, "m_1c");
static_assert(offsetof(CUnk_2de330, m_24) == 0x24, "m_24");
