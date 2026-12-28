#pragma once
// src: server.dll:0xbd06f0..0xbd1adc, client.dll:0xbf2710..0xbf356c (tier1 CResourceNameTable, bf_write, CLZSS);
//      callers server.dll:0x72954f (CEntity2SaveRestore::StreamEntitiesToFile), 0x729f0a, 0x73cbc8;
//      embedded at CSaveRestoreData + 0x3b8 (CGameSaveRestoreInfo + 0x390, sizeof 0x198).
// Standalone Source 2 tier1 resource-name table + bitbuf writer header (reads tier0_memalloc.h read-only).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"

struct CResourceSymbol {
    uint16_t m_Id; // +0x00

    explicit CResourceSymbol(uint16_t id = 0xFFFF) : m_Id(id) {}
};
static_assert(sizeof(CResourceSymbol) == 0x02, "CResourceSymbol size");

// src: server.dll:0xbe94c0 (~CUtlSymbolTable, sizeof 0x80), 0xbe9550 (String);
//      prefixed to avoid ODR collision with gameeventmanager.h CUtlSymbolTable.
class CResourceSymbolTable {
public:
    int GetNumStrings() const { return m_nStringsCount; }
    const char* String(const CResourceSymbol& id) const; // src: server.dll:0xbe9550
    CResourceSymbol Find(const char* pString) const;     // src: server.dll:0xbe9410, client.dll:0xc04600
    CResourceSymbol AddString(const char* pString);      // src: server.dll:0xbe8ef0, client.dll:0xc040e0
    void RemoveAll();                                    // src: server.dll:0xbe94c0, client.dll:0xc046b0

    void* m_pHashBuckets;       // +0x00 src: server.dll:0xbe950e
    int m_nBucketCount;         // +0x08 src: server.dll:0xbe950b
    int m_nBucketMask;          // +0x0c
    int m_nLookupCount;         // +0x10 src: server.dll:0xbe9504
    uint32_t m_nHashSeed;       // +0x14
    void* m_pHashFreeList;      // +0x18
    void* m_pHashBlocks;        // +0x20
    uint64_t m_nHashFlags;      // +0x28
    int m_nStringsCount;        // +0x30 src: server.dll:0xbd0cd9/0xbd0db7/0xbd0e7a
    const char** m_ppStrings;   // +0x38 src: server.dll:0xbe94db
    int m_nStringsAlloc;        // +0x40 src: server.dll:0xbe94f8
    int m_nStringsGrow;         // +0x44 src: server.dll:0xbe94cf
    void* m_pPoolHead;          // +0x48 src: server.dll:0xbe94fb (`call 0xbeec30`)
    int m_nPoolBlockSize;       // +0x50
    int m_nPoolBlocksPerBlob;   // +0x54
    int m_nPoolGrowMode;        // +0x58
    int m_nPoolBlocksAllocated; // +0x5c
    int m_nPoolPeakAlloc;       // +0x60
    uint16_t m_nPoolAlignment;  // +0x64
    uint16_t m_nPoolNumBlobs;   // +0x66
    const char* m_pPoolOwner;   // +0x68
    void* m_pPoolFreeHead;      // +0x70
    void* m_pPoolBlobHead;      // +0x78
};
static_assert(offsetof(CResourceSymbolTable, m_nStringsCount) == 0x30, "CResourceSymbolTable::m_nStringsCount offset");
static_assert(sizeof(CResourceSymbolTable) == 0x80, "CResourceSymbolTable size");

struct CResourceBaseNameString {
    char* m_pString; // +0x00

    CResourceBaseNameString() : m_pString(nullptr) {}
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Purge();                                         // src: server.dll:0xbdd1b0
    CResourceBaseNameString& operator=(const char* pStr); // src: server.dll:0xbdc7b0, client.dll:0xbf6550
};
static_assert(sizeof(CResourceBaseNameString) == 0x08, "CResourceBaseNameString size");

struct ResourceNameTableEntry_t {
    CResourceSymbol m_DirSymbol;       // +0x00 src: server.dll:0xbd0fa0
    CResourceBaseNameString m_BaseName;// +0x08 src: server.dll:0xbd102f
    CResourceSymbol m_ExtSymbol;       // +0x10 src: server.dll:0xbd1054
};
static_assert(offsetof(ResourceNameTableEntry_t, m_BaseName) == 0x08, "ResourceNameTableEntry_t::m_BaseName offset");
static_assert(offsetof(ResourceNameTableEntry_t, m_ExtSymbol) == 0x10, "ResourceNameTableEntry_t::m_ExtSymbol offset");
static_assert(sizeof(ResourceNameTableEntry_t) == 0x18, "ResourceNameTableEntry_t size");

// src: public/tier1/bitbuf.h; ctor server.dll:0xbde650, WriteBytes 0xbdeef0, WriteString 0xbdef00
class bf_write {
public:
    bf_write(void* pData, int nBytes, int nMaxBits = -1); // src: server.dll:0xbde650

    int GetNumBitsLeft() const { return m_nDataBits - m_iCurBit; }
    int GetNumBytesWritten() const { return (m_iCurBit + 7) >> 3; }
    void SetOverflowFlag() { m_bOverflow = true; }

    inline void WriteOneBit(int nValue) {
        if (m_iCurBit >= m_nDataBits) {
            SetOverflowFlag();
            return;
        }
        if (nValue) {
            m_pData[m_iCurBit >> 5] |= (1u << (m_iCurBit & 31));
        } else {
            m_pData[m_iCurBit >> 5] &= ~(1u << (m_iCurBit & 31));
        }
        ++m_iCurBit;
    }

    // noinline: FORCEINLINE in public/tier1/bitbuf.h
    __forceinline void WriteUBitLong(unsigned int curData, int numbits, bool bCheckRange = true) {
        if (GetNumBitsLeft() < numbits) {
            m_iCurBit = m_nDataBits;
            SetOverflowFlag();
            return;
        }

        int iCurBitMasked = m_iCurBit & 31;
        int iDWord = m_iCurBit >> 5;
        m_iCurBit += numbits;

        // Mask in a dword.
        uint32_t* __restrict pOut = &m_pData[iDWord];

        // Rotate data into dword alignment
        curData = (curData << iCurBitMasked) | (curData >> (32 - iCurBitMasked));

        // Calculate bitmasks for first and second word
        unsigned int temp = 1 << (numbits - 1);
        unsigned int mask1 = (temp * 2 - 1) << iCurBitMasked;
        unsigned int mask2 = (temp - 1) >> (31 - iCurBitMasked);

        // Only look beyond current word if necessary (avoid access violation)
        int i = mask2 & 1;
        uint32_t dword1 = pOut[0];
        uint32_t dword2 = pOut[i];

        // Drop bits into place
        dword1 ^= (mask1 & (curData ^ dword1));
        dword2 ^= (mask2 & (curData ^ dword2));

        // Note reversed order of writes so that dword1 wins if mask2 == 0 && i == 0
        pOut[i] = dword2;
        pOut[0] = dword1;
    }

    bool IsOverflowed() const { return m_bOverflow; } // src: public/tier1/bitbuf.h
    void WriteSBitLong(int data, int numbits);        // src: tier1/bitbuf.cpp (inlined in server.dll:0xbdef00)
    void WriteChar(int val);                          // src: tier1/bitbuf.cpp (inlined in server.dll:0xbdef00)
    bool WriteString(const char* pStr);               // src: server.dll:0xbdef00
    bool WriteBytes(const void* pBuf, int nBytes);    // src: server.dll:0xbdeef0
    bool WriteBits(const void* pInData, int nBits);   // src: public tier1/bitbuf.cpp; server.dll:0xbdeb50 (919 B)
    void WriteVarInt32(uint32_t data);                // src: public tier1/bitbuf.cpp; server.dll:0xbdf090 (554 B)
    void WriteVarInt64(uint64_t data);                // src: public tier1/bitbuf.cpp; client.dll:0xc098c0 (700 B)
    bool WriteBitsFromBuffer(class bf_read* pIn, int nBits); // src: public tier1/bitbuf.cpp; client.dll:0xc09260 (619 B)

    uint32_t* m_pData;         // +0x00
    int m_nDataBytes;          // +0x08
    int m_nDataBits;           // +0x0c
    int m_iCurBit;             // +0x10
    bool m_bOverflow;          // +0x14
    bool m_bAssertOnOverflow;  // +0x15
    const char* m_pDebugName;  // +0x18
};
static_assert(sizeof(bf_write) == 0x20, "bf_write size");

// src: public/tier1/lzss.h; Compress server.dll:0xbfd520
class CLZSS {
public:
    explicit CLZSS(int nWindowSize = 4096) : m_nWindowSize(nWindowSize) {}

    unsigned char* Compress(const unsigned char* pInput, int inputlen, unsigned int* pOutputSize, bool bNoHeader = false);
    unsigned int GetActualSize(const unsigned char* pInput); // src: server.dll:0xbfd8b0
    unsigned int SafeUncompress(const unsigned char* pInput, unsigned char* pOutput, unsigned int unBufSize); // src: server.dll:0xbfd8d0

    void* m_pHashTable; // +0x00
    void* m_pHashLinks; // +0x08
    int m_nWindowSize;  // +0x10
};
static_assert(offsetof(CLZSS, m_nWindowSize) == 0x10, "CLZSS::m_nWindowSize offset");

// src: server.dll:0xbd0c80, client.dll:0xbf2710 (sizeof 0x198; embedded at CSaveRestoreData + 0x3b8)
class CResourceNameTable {
public:
    void WriteToBitBuf(bf_write& outBuf);        // src: server.dll:0xbd0c80, client.dll:0xbf2710 (1757B)
    bool ReadFromBitBuf(class bf_read& inBuf);   // src: server.dll:0xbd1360, client.dll:0xbf2df0 (1916B)
    int32_t AddResourceName(const char* pszName); // src: server.dll:0xbd06f0, client.dll:0xbf2180 (683B); guess: name
    void InsertMultipleBefore(int elem, int num); // src: server.dll:0xbd0a60 (CUtlVector<ResourceNameTableEntry_t>::InsertMultipleBefore)

    int m_nEntryCount;                    // +0x00
    ResourceNameTableEntry_t* m_pEntries; // +0x08
    int m_nEntriesAlloc;                  // +0x10
    int m_nEntriesGrow;                   // +0x14
    CResourceSymbolTable m_FullNameTable; // +0x18 (+0x48 = GetNumStrings())
    CResourceSymbolTable m_DirTable;      // +0x98 (+0xc8 = GetNumStrings())
    CResourceSymbolTable m_ExtTable;      // +0x118 (+0x148 = GetNumStrings())
};
static_assert(offsetof(CResourceNameTable, m_FullNameTable) == 0x18, "CResourceNameTable::m_FullNameTable offset");
static_assert(offsetof(CResourceNameTable, m_DirTable) == 0x98, "CResourceNameTable::m_DirTable offset");
static_assert(offsetof(CResourceNameTable, m_ExtTable) == 0x118, "CResourceNameTable::m_ExtTable offset");
static_assert(sizeof(CResourceNameTable) == 0x198, "CResourceNameTable size");
