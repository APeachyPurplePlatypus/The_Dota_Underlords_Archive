// src: guess - lexicographical less-than comparator for SSO int16_t array (client.dll:0x3186e0)
#include <stddef.h>
#include <stdint.h>

struct SmallI16Array {
    union {
        int16_t* m_pHeap;    // +0x00
        int16_t m_Inline[8];
    };
    int16_t m_nLength;       // +0x10
    bool m_bHeap;            // +0x12

    const int16_t* Data() const {
        return m_bHeap ? m_pHeap : m_Inline;
    }

    int Compare(const SmallI16Array& other) const {
        int lenA = m_nLength;
        int lenB = other.m_nLength;
        int nMin = (lenA < lenB) ? lenA : lenB;
        if (nMin > 0) {
            const int16_t* pA = Data();
            const int16_t* pB = other.Data();
            for (int i = 0; i < nMin; ++i) {
                if (pA[i] < pB[i]) return -1;
                if (pA[i] > pB[i]) return 1;
            }
        }
        if (lenA == lenB) return 0;
        return (lenA < lenB) ? -1 : 1;
    }

    bool operator<(const SmallI16Array& other) const; // src: guess - compare lengths and elements (client.dll:0x3186e0)
};

bool SmallI16Array::operator<(const SmallI16Array& other) const {
    return Compare(other) < 0;
}
