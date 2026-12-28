#pragma once
// src: server.dll:0x988780, client.dll:0x8a2e10 (ReadUsercmd)
// Source 2 bitbuffer user-command deserialization (bf_read + CUserCmdData + ReadUsercmd).

#include <stddef.h>
#include <stdint.h>

unsigned int MD5_PseudoRandom(unsigned int nSeed);

class bf_read {
public:
    const uint32_t* m_pData; // +0x00
    int m_nDataBytes;        // +0x08
    int m_nDataBits;         // +0x0c
    int m_iCurBit;           // +0x10
    bool m_bOverflow;        // +0x14 src: public/tier1/bitbuf.h (set at server.dll:0xbdea35, bf_read::ReadVarInt32)
    bool m_bAssertOnOverflow;// +0x15 src: public/tier1/bitbuf.h (server.dll:0xbde622)
    const char* m_pDebugName;// +0x18 src: public/tier1/bitbuf.h (server.dll:0xbde626)

    bf_read() = default;
    bf_read(const void* pData, int nBytes, int nBits = -1); // src: server.dll:0xbde620

    int GetNumBitsLeft() const { return m_nDataBits - m_iCurBit; }
    void SetOverflowFlag(); // src: server.dll:0xbdeb40
    float ReadBitFloat();
    void ReadBytes(void* pOut, int nBytes);                 // src: server.dll:0xbde8c0
    bool ReadString(char* pStr, int bufLen, bool bLine = false, int* pOutNumChars = nullptr); // src: server.dll:0xbde910
    uint32_t ReadVarInt32(); // src: public tier1/bitbuf.cpp; server.dll:0xbdea00 / client.dll:0xc08d70 (146 B)
    uint64_t ReadVarInt64(); // src: public tier1/bitbuf.cpp; server.dll:0xbdeaa0 / client.dll:0xc08e10 (142 B)
    bool IsOverflowed() const { return m_bOverflow; } // src: public/tier1/bitbuf.h

    // src: public/tier1/bitbuf.h bf_read::ReadUBitLong (the `(2 << (numbits-1)) - 1` mask form of this build, as
    //      in convar_bitbuf_p21.h; expanded in ReadVarInt32 / ReadVarInt64 and bf_write::WriteBitsFromBuffer)
    unsigned int ReadUBitLong(int numbits) {
        if (m_nDataBits - m_iCurBit < numbits) {
            m_iCurBit = m_nDataBits;
            SetOverflowFlag();
            return 0;
        }

        unsigned int iStartBit = m_iCurBit & 31u;
        int iLastBit = m_iCurBit + numbits - 1;
        unsigned int iWordOffset1 = m_iCurBit >> 5;
        unsigned int iWordOffset2 = iLastBit >> 5;
        m_iCurBit += numbits;

        unsigned int bitmask = (2 << (numbits - 1)) - 1;

        unsigned int dw1 = m_pData[iWordOffset1] >> iStartBit;
        unsigned int dw2 = m_pData[iWordOffset2] << (32 - iStartBit);

        return (dw1 | dw2) & bitmask;
    }

    int ReadOneBit() {
        if (m_nDataBits - m_iCurBit <= 0) {
            SetOverflowFlag();
            return 0;
        }
        uint32_t nVal = m_pData[m_iCurBit >> 5] >> (m_iCurBit & 31);
        ++m_iCurBit;
        return static_cast<int>(nVal & 1u);
    }
};
static_assert(offsetof(bf_read, m_nDataBits) == 0x0c, "bf_read::m_nDataBits");
static_assert(offsetof(bf_read, m_iCurBit) == 0x10, "bf_read::m_iCurBit");

class CUserCmdData {
public:
    virtual ~CUserCmdData();  // +0x00 (vtable pointer)
    int m_nCommandNumber;     // +0x08
    int m_nTickCount;         // +0x0c
    float m_flViewAnglePitch; // +0x10
    float m_flViewAngleYaw;   // +0x14
    float m_flViewAngleRoll;  // +0x18
    float m_flForwardMove;    // +0x1c
    float m_flSideMove;       // +0x20
    float m_flUpMove;         // +0x24
    uint64_t m_nButtons;      // +0x28
    uint8_t m_nImpulse;       // +0x30
    int m_nWeaponSelect;      // +0x34
    int m_nWeaponSubType;     // +0x38
    int m_nRandomSeed;        // +0x3c
    int16_t m_nMouseDx;       // +0x40
    int16_t m_nMouseDy;       // +0x42

    CUserCmdData& operator=(const CUserCmdData& src);
};
static_assert(offsetof(CUserCmdData, m_nCommandNumber) == 0x08, "CUserCmdData::m_nCommandNumber");
static_assert(offsetof(CUserCmdData, m_nButtons) == 0x28, "CUserCmdData::m_nButtons");
static_assert(offsetof(CUserCmdData, m_nRandomSeed) == 0x3c, "CUserCmdData::m_nRandomSeed");
static_assert(offsetof(CUserCmdData, m_nMouseDy) == 0x42, "CUserCmdData::m_nMouseDy");

void ReadUsercmd(bf_read* pBuf, CUserCmdData* pMove, CUserCmdData* pFrom);
