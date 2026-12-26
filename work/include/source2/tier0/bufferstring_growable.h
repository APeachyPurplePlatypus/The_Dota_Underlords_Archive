#pragma once
// src: public Source 2 SDK tier0/bufferstring.h CBufferStringGrowable: a CBufferString that starts in a buffer of its own.
//      Shipped form: client.dll:0x8ef555 (length 0, 0xc0000100 = 256 characters on the stack, heap allowed), 0x8ef342 (50).
#include "bufferstring.h"

template <size_t MAX_SIZE>
class CBufferStringGrowable : public CBufferString {
public:
    // SDK form: the size is added after the base is made (stored last at server.dll:0xbff32a)
    CBufferStringGrowable() { m_nAllocatedSize |= MAX_SIZE; }

    // the flag is tested as it stands (bt / jae at client.dll:0x8ef5c1)
    const char* Get() const {
        if (m_nAllocatedSize & STACK_ALLOCATED_MARKER) {
            return m_szString;
        }
        return (m_nAllocatedSize & LENGTH_MASK) > 0 ? m_pString : "";
    }

private:
    char m_FixedData[MAX_SIZE - 8]; // the first eight characters stand in the union of the base class
};
static_assert(sizeof(CBufferStringGrowable<256>) == 0x108, "CBufferStringGrowable size");
