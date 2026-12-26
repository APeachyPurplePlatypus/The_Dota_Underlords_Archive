// src: RTTI - .?AVCRegistry@@ (client.dll:0x94ab50, 0x94ac10, 0x94acd0, 0x94ad90; 190 B each)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <malloc.h>
#include <stdint.h>
#include <string.h>

#ifndef stackalloc
#define stackalloc(_size) ((void*)((((uintptr_t)_alloca((((_size) + 16) + 15) & ~15)) + 16) & ~(uintptr_t)15))
#endif

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf

// src: RTTI - .?AVCRegistry@@
class CRegistry {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int ReadInt(const char* pKey, int nDefault);                                    // slot 4 (+0x20)
    virtual int ReadIntSub(const char* pKey, const char* pSubKey, int nDefault);            // slot 5 (+0x28)
    virtual void WriteInt(const char* pKey, int nValue);                                    // slot 6 (+0x30)
    virtual void v7();
    virtual void WriteString(const char* pKey, const char* pValue);                         // slot 8 (+0x40)
    virtual void v9();
    virtual void WriteBinary(const char* pKey, const void* pValue);                         // slot 10 (+0x50)
    virtual void WriteIntSub(const char* pKey, const char* pSubKey, int nValue);            // slot 11
    virtual void WriteStringSub(const char* pKey, const char* pSubKey, const char* pValue); // slot 12
    virtual void WriteBinarySub(const char* pKey, const char* pSubKey, const void* pValue); // slot 13
};

int CRegistry::ReadIntSub(const char* pKey, const char* pSubKey, int nDefault) {
    int nKeyLen = (int)strlen(pKey);
    int nSubLen = (int)strlen(pSubKey);
    char* pFullKey = (char*)stackalloc(nKeyLen + nSubLen + 2);
    V_snprintf(pFullKey, nKeyLen + nSubLen + 2, "%s\\%s", pKey, pSubKey);
    return ReadInt(pFullKey, nDefault);
}

void CRegistry::WriteIntSub(const char* pKey, const char* pSubKey, int nValue) {
    int nKeyLen = (int)strlen(pKey);
    int nSubLen = (int)strlen(pSubKey);
    char* pFullKey = (char*)stackalloc(nKeyLen + nSubLen + 2);
    V_snprintf(pFullKey, nKeyLen + nSubLen + 2, "%s\\%s", pKey, pSubKey);
    WriteInt(pFullKey, nValue);
}

void CRegistry::WriteStringSub(const char* pKey, const char* pSubKey, const char* pValue) {
    int nKeyLen = (int)strlen(pKey);
    int nSubLen = (int)strlen(pSubKey);
    char* pFullKey = (char*)stackalloc(nKeyLen + nSubLen + 2);
    V_snprintf(pFullKey, nKeyLen + nSubLen + 2, "%s\\%s", pKey, pSubKey);
    WriteString(pFullKey, pValue);
}

void CRegistry::WriteBinarySub(const char* pKey, const char* pSubKey, const void* pValue) {
    int nKeyLen = (int)strlen(pKey);
    int nSubLen = (int)strlen(pSubKey);
    char* pFullKey = (char*)stackalloc(nKeyLen + nSubLen + 2);
    V_snprintf(pFullKey, nKeyLen + nSubLen + 2, "%s\\%s", pKey, pSubKey);
    WriteBinary(pFullKey, pValue);
}
