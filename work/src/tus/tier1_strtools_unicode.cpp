// tier1/strtools_unicode.cpp - Unicode transcoding helpers (one translation unit).
// src: public Source SDK 2013 tier1/strtools_unicode.cpp (bodies below are the SDK text); the unmodified SDK file
//      reproduces Q_UTF8ToUChar32 byte for byte (client.dll 0xc12930, 376 B).
// Recipe: tier1 area, toolset 14.29.30148 valve /Ob3 /fp:fast.

#include <stdint.h>

typedef uint8_t uint8;   // public/tier0/basetypes.h
typedef uint32_t uint32; // public/tier0/basetypes.h
typedef uint32 uchar32;  // public/tier0/basetypes.h

//-----------------------------------------------------------------------------
// Purpose: determine if a uchar32 represents a valid Unicode code point
//-----------------------------------------------------------------------------
bool Q_IsValidUChar32(uchar32 uVal) {
    // Values > 0x10FFFF are explicitly invalid; ditto for UTF-16 surrogate halves,
    // values ending in FFFE or FFFF, or values in the 0x00FDD0-0x00FDEF reserved range
    return (uVal < 0x110000u) && ((uVal - 0x00D800u) > 0x7FFu) && ((uVal & 0xFFFFu) < 0xFFFEu) &&
           ((uVal - 0x00FDD0u) > 0x1Fu);
}

// Decode one character from a UTF-8 encoded string. Treats 6-byte CESU-8 sequences
// as a single character, as if they were a correctly-encoded 4-byte UTF-8 sequence.
// src: client.dll 0xc12930
int Q_UTF8ToUChar32(const char* pUTF8_, uchar32& uValueOut, bool& bErrorOut) {
    const uint8* pUTF8 = (const uint8*)pUTF8_;

    int nBytes = 1;
    uint32 uValue = pUTF8[0];
    uint32 uMinValue = 0;

    // 0....... single byte
    if (uValue < 0x80)
        goto decodeFinishedNoCheck;

    // Expecting at least a two-byte sequence with 0xC0 <= first <= 0xF7 (110...... and 11110...)
    if ((uValue - 0xC0u) > 0x37u || (pUTF8[1] & 0xC0) != 0x80)
        goto decodeError;

    uValue = (uValue << 6) - (0xC0 << 6) + pUTF8[1] - 0x80;
    nBytes = 2;
    uMinValue = 0x80;

    // 110..... two-byte lead byte
    if (!(uValue & (0x20 << 6)))
        goto decodeFinished;

    // Expecting at least a three-byte sequence
    if ((pUTF8[2] & 0xC0) != 0x80)
        goto decodeError;

    uValue = (uValue << 6) - (0x20 << 12) + pUTF8[2] - 0x80;
    nBytes = 3;
    uMinValue = 0x800;

    // 1110.... three-byte lead byte
    if (!(uValue & (0x10 << 12)))
        goto decodeFinishedMaybeCESU8;

    // Expecting a four-byte sequence, longest permissible in UTF-8
    if ((pUTF8[3] & 0xC0) != 0x80)
        goto decodeError;

    uValue = (uValue << 6) - (0x10 << 18) + pUTF8[3] - 0x80;
    nBytes = 4;
    uMinValue = 0x10000;

    // 11110... four-byte lead byte. fall through to finished.

decodeFinished:
    if (uValue >= uMinValue && Q_IsValidUChar32(uValue)) {
    decodeFinishedNoCheck:
        uValueOut = uValue;
        bErrorOut = false;
        return nBytes;
    }
decodeError:
    uValueOut = '?';
    bErrorOut = true;
    return nBytes;

decodeFinishedMaybeCESU8:
    // Do we have a full UTF-16 surrogate pair that's been UTF-8 encoded afterwards?
    // That is, do we have 0xD800-0xDBFF followed by 0xDC00-0xDFFF? If so, decode it all.
    if ((uValue - 0xD800u) < 0x400u && pUTF8[3] == 0xED && (uint8)(pUTF8[4] - 0xB0) < 0x10 &&
        (pUTF8[5] & 0xC0) == 0x80) {
        uValue = 0x10000 + ((uValue - 0xD800u) << 10) + ((uint8)(pUTF8[4] - 0xB0) << 6) + pUTF8[5] - 0x80;
        nBytes = 6;
        uMinValue = 0x10000;
    }
    goto decodeFinished;
}
