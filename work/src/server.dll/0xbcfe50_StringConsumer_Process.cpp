// src: imp tier0.dll!?SetPtr@CBufferString@@QEAAXPEADHH_N1@Z
#include <stdint.h>

class CBufferString {
public:
    CBufferString() : m_nLength(0), m_nAllocatedSize(0xc0000008), m_pString(nullptr) {}
    ~CBufferString() { Purge(0); }
    __declspec(dllimport) void SetPtr(char* pBuf, int nBufferChars, int nLength, bool bFree, bool bCopy);
    __declspec(dllimport) void Purge(int nAllocatedSize);

private:
    int m_nLength;
    int m_nAllocatedSize;
    char* m_pString;
};

class StringConsumer {
public:
    void Process(char* pStr, int nLen, bool bFlag);
private:
    void ProcessBuffer(const CBufferString* pBuf, bool bFlag);
};

void StringConsumer::Process(char* pStr, int nLen, bool bFlag) {
    CBufferString buf;
    buf.SetPtr(pStr, nLen, 0, false, false);
    ProcessBuffer(&buf, bFlag);
}
