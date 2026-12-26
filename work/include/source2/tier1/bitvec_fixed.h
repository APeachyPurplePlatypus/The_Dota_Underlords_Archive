#pragma once
// src: public Source SDK tier1/bitvec.h CFixedBitVecBase<NUM_BITS> and CBitVecT::Clear, on top of the CBitVecT of utlhashmaplarge.h.
// CBitVec of tier1/bitvec.h has one IsBitSet(int) with a sign-extended word index; the SDK's Get takes a uint32 while Set and
// Clear take an int, and the shipped code shows both shifts side by side (server.dll:0x8f33ed `shr`, 0x8f3406 `sar`).
// CBitVec cannot be corrected in place cheaply: entity_common.h includes it.
#include "utlhashmaplarge.h"

template <int NUM_BITS>
class CFixedBitVecBase {
public:
    static int GetNumDWords() { return (NUM_BITS + 31) / 32; }
    uint32_t* Base() { return m_Ints; }
    const uint32_t* Base() const { return m_Ints; }

private:
    uint32_t m_Ints[(NUM_BITS + 31) / 32];
};

// guess: name (the SDK's CBitVec<NUM_BITS>)
template <int NUM_BITS>
class CFixedBitVec : public CBitVecT<CFixedBitVecBase<NUM_BITS> > {
public:
    void Clear(int bitNum) {
        uint32_t* pInt = this->Base() + (bitNum >> 5);
        *pInt &= ~(1 << (bitNum & 31));
    }
};
