// src: FUN_ba39a0 (server.dll @ 0xba39a0, 82 B chain; twin client.dll 0xaf2a50)
#include <stdint.h>
#include <stddef.h>

void operator delete(void* p, size_t n);   // rva 0xb7f090 (sized)

class CObj {
public:
    ~CObj();                               // rva 0xbed1b0
    void* m_a;
    void* m_b;
};

class CUnk_ba39a0 {
public:
    uint64_t unk00;   // +0x00
    int m_8;          // +0x08
    uint32_t unk0c;   // +0x0c
    void* m_10;       // +0x10
    void* m_18;       // +0x18
    CObj* m_20;       // +0x20
    uint8_t m_28;     // +0x28
    void Reset();
};

void CUnk_ba39a0::Reset()
{
    if (m_28) {
        CObj* p = m_20;
        if (p)
            delete p;
        m_28 = 0;
    }
    m_20 = nullptr;
    m_10 = nullptr;
    m_18 = nullptr;
    m_8 = 0;
}
static_assert(offsetof(CUnk_ba39a0, m_8) == 0x08, "m_8");
static_assert(offsetof(CUnk_ba39a0, m_20) == 0x20, "m_20");
static_assert(offsetof(CUnk_ba39a0, m_28) == 0x28, "m_28");
