// src: guess - DACShareCode_t::ToString (server.dll:0x322970, client.dll:0x6c7c30, 656 B twin)
// Compresses the 0x1a8-byte board snapshot with Snappy, Base64-encodes it, prepends version char '8',
// validates by decoding into a scratch DACShareCode_t, and returns a CUtlString.
#include <stdint.h>
#include <string>

#include "source2/dac_share_code.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlstring.h"

namespace snappy {
size_t Compress(const char* input, size_t input_length, std::string* compressed);
}

extern int Base64Encode(char* pOut, uint32_t nOutSize, const void* pIn, uint32_t nInSize);
extern bool DACShareCode_FromString(DACShareCode_t* pOut, const std::string& strCode);

static inline void Base64EncodeToString(const char* pData, size_t nSize, std::string& strOut) {
    CUtlBuffer buf;
    uint32_t nBufSize = (((uint32_t)nSize + 2u) / 3u) * 4u + 1u;
    buf.EnsureCapacity((int)nBufSize);
    int nEncoded = Base64Encode((char*)buf.Base(), nBufSize, pData, (uint32_t)nSize);
    CUtlString strEncoded;
    strEncoded.Append((const char*)buf.Base(), nEncoded);
    strOut = strEncoded.Get();
}

CUtlString DACShareCode_t::ToString() const {
    std::string strOut;
    std::string strCompressed;
    size_t nCompressedSize = snappy::Compress((const char*)this, sizeof(*this), &strCompressed);
    if (nCompressedSize != 0) {
        Base64EncodeToString(strCompressed.c_str(), nCompressedSize, strOut);
        strOut.insert(0, 1, '8');
    }

    DACShareCode_t testCode;
    DACShareCode_FromString(&testCode, strOut);
    return CUtlString(strOut.c_str());
}
