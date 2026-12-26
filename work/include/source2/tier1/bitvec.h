#pragma once
// src: public Source SDK 2013 tier1/bitvec.h (CBitVec<NUM_BITS>: fixed-size bit vector stored as 32-bit words).
//      Used as a schema field type: client.dll:0x307cb0 registers C_RopeKeyframe's first field as the atomic
//      "CBitVec" with size 4, alignment 4 and the integer template argument 10.
#include <stdint.h>
#include <string.h>

// public SDK tier1/bitvec.h CBitVecAccessor
class CBitVecAccessor {
public:
    CBitVecAccessor(uint32_t* pDWords, int iBit) : m_pDWords(pDWords), m_iBit(iBit) {}
    void operator=(int val)
    {
        if (val)
            m_pDWords[m_iBit >> 5] |= (1 << (m_iBit & 31));
        else
            m_pDWords[m_iBit >> 5] &= ~static_cast<unsigned long>(1 << (m_iBit & 31));
    }

private:
    uint32_t* m_pDWords;
    int m_iBit;
};

template <int NUM_BITS>
class CBitVec {
public:
    CBitVec() {
        for (int i = 0; i < NUM_INTS; ++i) {
            m_Ints[i] = 0;
        }
    }
    void ClearAll() { memset(m_Ints, 0, sizeof(m_Ints)); } // public SDK, server.dll:0xb070d5
    bool IsBitSet(int nBit) const { return (m_Ints[nBit >> 5] & (1u << (nBit & 31))) != 0; }
    void Set(int nBit) {
        uint32_t* pInt = m_Ints + (nBit >> 5);
        *pInt |= (1 << (nBit & 31));
    }
    void Clear(int nBit) { m_Ints[nBit >> 5] &= ~(1u << (nBit & 31)); }
    // public SDK element and word access; words read at client.dll:0x8adbb0
    CBitVecAccessor operator[](int i) { return CBitVecAccessor(m_Ints, i); }
    uint32_t GetDWord(int i) const { return m_Ints[i]; }
    void SetDWord(int i, uint32_t val) { m_Ints[i] = val; }

private:
    enum { NUM_INTS = (NUM_BITS + 31) / 32 };
    uint32_t m_Ints[NUM_INTS];
};
