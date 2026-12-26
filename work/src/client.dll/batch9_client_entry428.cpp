// src: guess - MSVC <algorithm> std::_Guess_median_unchecked & std::swap
// for 0x428-byte (1,064 B) entry struct sorted by int32 m_nSortKey (+0x20),
// with explicit field-by-field operator= copying two 512-byte char buffers.
// Targets: client.dll:0x285ae0, client.dll:0x285cb0 (452 B).

#include <algorithm>
#include <stdint.h>

struct MatchRecord1064 {
    int32_t m_nField0;
    int32_t m_nField4;
    int32_t m_nField8;
    int32_t m_nFieldC;
    int32_t m_nField10;
    int32_t m_nField14;
    int32_t m_nField18;
    int32_t m_nField1C;
    int32_t m_nSortKey;
    uint8_t m_nFlag;
    char m_szName[512];
    char m_szDetail[512];

    MatchRecord1064() = default;
    MatchRecord1064(const MatchRecord1064&) = default;

    MatchRecord1064& operator=(const MatchRecord1064& rhs) {
        m_nField0 = rhs.m_nField0;
        m_nField4 = rhs.m_nField4;
        m_nField8 = rhs.m_nField8;
        m_nFieldC = rhs.m_nFieldC;
        m_nField10 = rhs.m_nField10;
        m_nField14 = rhs.m_nField14;
        m_nField18 = rhs.m_nField18;
        m_nField1C = rhs.m_nField1C;
        m_nSortKey = rhs.m_nSortKey;
        m_nFlag = rhs.m_nFlag;
        for (int i = 0; i < 512; ++i) {
            m_szName[i] = rhs.m_szName[i];
        }
        for (int i = 0; i < 512; ++i) {
            m_szDetail[i] = rhs.m_szDetail[i];
        }
        return *this;
    }
};
static_assert(sizeof(MatchRecord1064) == 0x428, "MatchRecord1064 must be 0x428 bytes");

struct MatchRecord1064Less {
    bool operator()(const MatchRecord1064& lhs, const MatchRecord1064& rhs) const {
        return lhs.m_nSortKey < rhs.m_nSortKey;
    }
};

void Instantiate_MatchRecord1064_Sort(MatchRecord1064* first, MatchRecord1064* last) {
    std::sort(first, last, MatchRecord1064Less{});
}
