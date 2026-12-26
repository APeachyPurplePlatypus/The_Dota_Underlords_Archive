// src: imp tier0.dll!?AppendFormatV@CBufferString@@QEAAHPEBDPEAD@Z - reset status and format message (server.dll:0xb63b30, client.dll:0xab1770)
#include <stdint.h>
#include <stdarg.h>

class CBufferString {
public:
    int m_nLength;
    int m_nAllocatedSize;
    union {
        char* m_pString;
        char m_szString[8];
    };

    void Clear() {
        if ((m_nAllocatedSize & 0x3fffffff) > 0) {
            char* p = (m_nAllocatedSize & 0x40000000) ? m_szString : m_pString;
            p[0] = '\0';
        }
        m_nLength &= 0xc0000000;
    }

    __declspec(dllimport) int AppendFormatV(const char* pFormat, va_list pArgs);

    int FormatV(const char* pFormat, va_list pArgs) {
        Clear();
        return AppendFormatV(pFormat, pArgs);
    }
};

struct FormattedMsg {
    int32_t m_nStatus;
    int32_t m_nReserved;
    CBufferString m_Buffer;

    int FormatMessage(const char* pFormat, ...);
};

int FormattedMsg::FormatMessage(const char* pFormat, ...) {
    m_nStatus = 0;
    va_list args;
    va_start(args, pFormat);
    return m_Buffer.FormatV(pFormat, args);
}
