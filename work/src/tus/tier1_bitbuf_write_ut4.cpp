// src: public SDK tier1/bitbuf.cpp bf_write::WriteVarInt32 / bf_write::WriteBits; class bf_write as declared in
//      work/include/source2/tier1_resource_name_table.h (WriteUBitLong inline from public tier1/bitbuf.h).
// Recipe: tier1 area (14.29.30148 valve /Ob3 /fp:fast).

#include <string.h>
#include "source2/tier1_resource_name_table.h"
#include "source2/usercmd_bitbuf.h" // class bf_read

// src: public tier1/bitbuf.h namespace bitbuf
namespace bitbuf {
const int kMaxVarint32Bytes = 5;
const int kMaxVarintBytes = 10;
}

// src: tier0.dll export g_Tier1_BitWriteMasks (import read at server.dll:0xbdec97; row stride 0x84 = 33 masks);
//      public tier1/bitbuf.cpp g_BitWriteMasks[32][33]
extern "C" __declspec(dllimport) uint32_t g_Tier1_BitWriteMasks[32][33];

// ---- server.dll:0xbdeb50 / client.dll:0xc08ec0 (919 B) ----
bool bf_write::WriteBits(const void* pInData, int nBits)
{
    unsigned char* pOut = (unsigned char*)pInData;
    int nBitsLeft = nBits;

    // Bounds checking..
    if ((m_iCurBit + nBits) > m_nDataBits) {
        SetOverflowFlag();
        return false;
    }

    // Align output to dword boundary
    while (((size_t)pOut & 3) != 0 && nBitsLeft >= 8) {
        WriteUBitLong(*pOut, 8);
        ++pOut;
        nBitsLeft -= 8;
    }

    if (nBitsLeft >= 32) {
        if ((m_iCurBit & 7) == 0) {
            // current bit is byte aligned, do block copy
            int numbytes = nBitsLeft >> 3;
            int numbits = numbytes << 3;

            memcpy((char*)m_pData + (m_iCurBit >> 3), pOut, numbytes);
            pOut += numbytes;
            nBitsLeft -= numbits;
            m_iCurBit += numbits;
        } else {
            const uint32_t iBitsRight = (m_iCurBit & 31);
            const uint32_t iBitsLeft = 32 - iBitsRight;
            const int iBitsChanging = 32 + iBitsLeft; // how many bits are changed during one step
            unsigned int iDWord = m_iCurBit >> 5;

            uint32_t outWord = m_pData[iDWord];
            outWord &= g_Tier1_BitWriteMasks[iBitsRight][32]; // clear rightmost bits

            // Read dwords.
            while (nBitsLeft >= iBitsChanging) {
                uint32_t curData = *(uint32_t*)pOut;
                pOut += sizeof(uint32_t);

                outWord |= curData << iBitsRight;
                m_pData[iDWord] = outWord;

                ++iDWord;
                outWord = curData >> iBitsLeft;

                nBitsLeft -= 32;
                m_iCurBit += 32;
            }

            m_pData[iDWord] = outWord;

            // write remaining DWORD
            if (nBitsLeft >= 32) {
                WriteUBitLong(*((uint32_t*)pOut), 32);
                pOut += sizeof(uint32_t);
                nBitsLeft -= 32;
            }
        }
    }

    // write remaining bytes
    while (nBitsLeft >= 8) {
        WriteUBitLong(*pOut, 8);
        ++pOut;
        nBitsLeft -= 8;
    }

    // write remaining bits
    if (nBitsLeft) {
        WriteUBitLong(*pOut, nBitsLeft);
    }

    return !IsOverflowed();
}

// ---- server.dll:0xbdf090 / client.dll:0xc09690 (554 B) ----
void bf_write::WriteVarInt32(uint32_t data)
{
    // Check if align and we have room, slow path if not
    if ((m_iCurBit & 7) == 0 && (m_iCurBit + bitbuf::kMaxVarint32Bytes * 8) <= m_nDataBits) {
        uint8_t* target = ((uint8_t*)m_pData) + (m_iCurBit >> 3);

        target[0] = static_cast<uint8_t>(data | 0x80);
        if (data >= (1 << 7)) {
            target[1] = static_cast<uint8_t>((data >> 7) | 0x80);
            if (data >= (1 << 14)) {
                target[2] = static_cast<uint8_t>((data >> 14) | 0x80);
                if (data >= (1 << 21)) {
                    target[3] = static_cast<uint8_t>((data >> 21) | 0x80);
                    if (data >= (1 << 28)) {
                        target[4] = static_cast<uint8_t>(data >> 28);
                        m_iCurBit += 5 * 8;
                        return;
                    } else {
                        target[3] &= 0x7F;
                        m_iCurBit += 4 * 8;
                        return;
                    }
                } else {
                    target[2] &= 0x7F;
                    m_iCurBit += 3 * 8;
                    return;
                }
            } else {
                target[1] &= 0x7F;
                m_iCurBit += 2 * 8;
                return;
            }
        } else {
            target[0] &= 0x7F;
            m_iCurBit += 1 * 8;
            return;
        }
    } else { // Slow path
        while (data > 0x7F) {
            WriteUBitLong((data & 0x7F) | 0x80, 8);
            data >>= 7;
        }
        WriteUBitLong(data & 0x7F, 8);
    }
}

// ---- client.dll:0xc098c0 (700 B, 4 chunks) ----
// src: public SDK tier1/bitbuf.cpp bf_write::WriteVarInt64 (text unchanged; the AssertFatalMsg after the size tree
//      compiles to nothing in this build)
void bf_write::WriteVarInt64( uint64_t data )
{
	// Check if align and we have room, slow path if not
	if ( (m_iCurBit & 7) == 0 && (m_iCurBit + bitbuf::kMaxVarintBytes * 8 ) <= m_nDataBits )
	{
		uint8_t *target = ((uint8_t*)m_pData) + (m_iCurBit>>3);

		// Splitting into 32-bit pieces gives better performance on 32-bit
		// processors.
		uint32_t part0 = static_cast<uint32_t>(data      );
		uint32_t part1 = static_cast<uint32_t>(data >> 28);
		uint32_t part2 = static_cast<uint32_t>(data >> 56);

		int size;

		// Here we can't really optimize for small numbers, since the data is
		// split into three parts.  Cheking for numbers < 128, for instance,
		// would require three comparisons, since you'd have to make sure part1
		// and part2 are zero.  However, if the caller is using 64-bit integers,
		// it is likely that they expect the numbers to often be very large, so
		// we probably don't want to optimize for small numbers anyway.  Thus,
		// we end up with a hardcoded binary search tree...
		if ( part2 == 0 )
		{
			if ( part1 == 0 )
			{
				if ( part0 < (1 << 14) )
				{
					if ( part0 < (1 << 7) )
					{
						size = 1; goto size1;
					}
					else
					{
						size = 2; goto size2;
					}
				}
				else
				{
					if ( part0 < (1 << 21) )
					{
						size = 3; goto size3;
					}
					else
					{
						size = 4; goto size4;
					}
				}
			}
			else
			{
				if ( part1 < (1 << 14) )
				{
					if ( part1 < (1 << 7) )
					{
						size = 5; goto size5;
					}
					else
					{
						size = 6; goto size6;
					}
				}
				else
				{
					if ( part1 < (1 << 21) )
					{
						size = 7; goto size7;
					}
					else
					{
						size = 8; goto size8;
					}
				}
			}
		}
		else
		{
			if ( part2 < (1 << 7) )
			{
				size = 9; goto size9;
			}
			else
			{
				size = 10; goto size10;
			}
		}

		size10: target[9] = static_cast<uint8_t>((part2 >>  7) | 0x80);
		size9 : target[8] = static_cast<uint8_t>((part2      ) | 0x80);
		size8 : target[7] = static_cast<uint8_t>((part1 >> 21) | 0x80);
		size7 : target[6] = static_cast<uint8_t>((part1 >> 14) | 0x80);
		size6 : target[5] = static_cast<uint8_t>((part1 >>  7) | 0x80);
		size5 : target[4] = static_cast<uint8_t>((part1      ) | 0x80);
		size4 : target[3] = static_cast<uint8_t>((part0 >> 21) | 0x80);
		size3 : target[2] = static_cast<uint8_t>((part0 >> 14) | 0x80);
		size2 : target[1] = static_cast<uint8_t>((part0 >>  7) | 0x80);
		size1 : target[0] = static_cast<uint8_t>((part0      ) | 0x80);

		target[size-1] &= 0x7F;
		m_iCurBit += size * 8;
	}
	else // slow path
	{
		while ( data > 0x7F ) 
		{
			WriteUBitLong( (data & 0x7F) | 0x80, 8 );
			data >>= 7;
		}
		WriteUBitLong( data & 0x7F, 8 );
	}
}

// ---- server.dll:0xbdeb40 (bf_read::SetOverflowFlag, inlined in bitbuf.cpp callers) ----
void bf_read::SetOverflowFlag()
{
	m_bOverflow = true;
}

// ---- client.dll:0xc09260 (619 B, 5 chunks) ----
// src: public SDK tier1/bitbuf.cpp bf_write::WriteBitsFromBuffer
bool bf_write::WriteBitsFromBuffer( bf_read *pIn, int nBits )
{
	// This could be optimized a little by
	while ( nBits > 32 )
	{
		WriteUBitLong( pIn->ReadUBitLong( 32 ), 32 );
		nBits -= 32;
	}

	WriteUBitLong( pIn->ReadUBitLong( nBits ), nBits );
	return !IsOverflowed() && !pIn->IsOverflowed();
}

// ---- server.dll:0xbdea00 / client.dll:0xc08d70 (146 B) ----
// src: public SDK tier1/bitbuf.cpp bf_read::ReadVarInt32
uint32_t bf_read::ReadVarInt32()
{
	uint32_t result = 0;
	int count = 0;
	uint32_t b;

	do 
	{
		if ( count == bitbuf::kMaxVarint32Bytes ) 
		{
			return result;
		}
		b = ReadUBitLong( 8 );
		result |= (b & 0x7F) << (7 * count);
		++count;
	} while (b & 0x80);

	return result;
}

// ---- server.dll:0xbdeaa0 / client.dll:0xc08e10 (142 B) ----
// src: public SDK tier1/bitbuf.cpp bf_read::ReadVarInt64
uint64_t bf_read::ReadVarInt64()
{
	uint64_t result = 0;
	int count = 0;
	uint64_t b;

	do 
	{
		if ( count == bitbuf::kMaxVarintBytes ) 
		{
			return result;
		}
		b = ReadUBitLong( 8 );
		result |= static_cast<uint64_t>(b & 0x7F) << (7 * count);
		++count;
	} while (b & 0x80);

	return result;
}
