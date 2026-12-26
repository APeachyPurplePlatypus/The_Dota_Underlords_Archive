// src: guess - Push Elem40_t to CUtlVector at +0x80 (server.dll:0xbcc1f0, client.dll:0xbe26d0)
#include <cstdint>
#include "source2/tier1/utlvector.h"

struct Sub32_t {
    uint64_t m_a, m_b, m_c, m_d;
};

struct Elem40_t {
    uint64_t m_uKey;
    Sub32_t m_data;
};

class CBcc1Host {
public:
    uint64_t m_header[0x80 / 8];
    CUtlVector<Elem40_t> m_vecItems;

    void Push(uint64_t uKey, const Sub32_t& data) {
        Elem40_t item;
        item.m_uKey = uKey;
        item.m_data = data;
        m_vecItems.AddToTail(item);
    }
};

void ForcePush40(CBcc1Host* p, uint64_t k, const Sub32_t& d) { p->Push(k, d); }