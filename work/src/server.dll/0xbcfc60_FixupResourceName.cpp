// src: str "FixupResourceName: Illegal full path passed in (\"%s\")!\n" (server.dll:0xc7a9d8)
// server.dll:0xbcfc60 (488 B), client.dll:0xbf1a10 (488 B)
// Recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stdint.h>

extern "C" {
__declspec(dllimport) bool V_IsAbsolutePath(const char* pStr);
__declspec(dllimport) const char* V_GetFileExtension(const char* pPath);
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class CBufferString {
public:
    enum EAllocationFlags {
        LENGTH_MASK = 0x3FFFFFFF,
        ALLOW_HEAP_ALLOCATION = 0x80000000,
        STACK_ALLOCATED_MARKER = 0x40000000,
    };

    int Length() const { return m_nLength & LENGTH_MASK; }
    uint32_t AllocatedNum() const { return m_nAllocatedSize & LENGTH_MASK; }
    const char* Get() const {
        if (m_nAllocatedSize & STACK_ALLOCATED_MARKER) {
            return m_szString;
        }
        return AllocatedNum() > 0 ? m_pString : "";
    }
    const char* GetExtension() const {
        if (Length() == 0) {
            return nullptr;
        }
        return V_GetFileExtension(Get());
    }
    void Clear() {
        if ((m_nAllocatedSize & LENGTH_MASK) > 0) {
            char* pBuf = (m_nAllocatedSize & STACK_ALLOCATED_MARKER) ? m_szString : m_pString;
            pBuf[0] = '\0';
        }
        m_nLength &= ~LENGTH_MASK;
    }

    __declspec(dllimport) const char* FixSlashes(char chSeparator);
    __declspec(dllimport) const char* FixupPathName();
    __declspec(dllimport) const char* SetExtension(const char* pExtension);
    __declspec(dllimport) void ToLowerFast(int nStart);

protected:
    int m_nLength;
    uint32_t m_nAllocatedSize;
    union {
        char* m_pString;
        char m_szString[8];
    };
};

struct ResourceTypeExt_t {
    uint64_t m_nType;
    char m_chNull;
};

bool FixupResourceName(uint64_t nResourceType, CBufferString* pName) {
    if (!pName->Length()) {
        pName->Clear();
        return true;
    }

    if (V_IsAbsolutePath(pName->Get()) || pName->Get()[0] == '/') {
        Warning("FixupResourceName: Illegal full path passed in (\"%s\")!\n", pName->Get());
        pName->Clear();
        return false;
    }

    ResourceTypeExt_t expectedExt;
    expectedExt.m_chNull = '\0';
    expectedExt.m_nType = nResourceType;

    const char* pszExpectedExt = reinterpret_cast<const char*>(&expectedExt);
    const char* pszExt = pName->GetExtension();
    if (!pszExt) {
        pName->SetExtension(pszExpectedExt);
    } else if (V_stricmp_fast(pszExpectedExt, pszExt) != 0) {
        Warning(
            "ERROR: Resource name \"%s\" has the incorrect extension \"%s\" for the specified resource type (expected \"%s\")!\n",
            pName->Get(),
            pName->GetExtension(),
            pszExpectedExt);
        pName->Clear();
        return false;
    }

    pName->FixupPathName();
    pName->ToLowerFast(0);
    pName->FixSlashes('/');
    return true;
}
