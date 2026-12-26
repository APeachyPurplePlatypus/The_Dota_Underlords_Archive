// src: guess - small dynamic initializers and tier1 constructor (host.dll: 0x001bb0, 0x0032d0, 0x2a4ca0)
#include <intrin.h>
#include <stdint.h>
#include <stdlib.h>

extern "C" {
    void __cdecl InitFeatureFlags_1edee0();
    void __cdecl AtexitDtor_2cc190();
    void __cdecl CUtlString_Set_2a22d0(void* pStr, const char* pszValue);
    void __cdecl AtexitDtor_2cc7b0();
    void __cdecl Table_Insert_2a4d50(void* self, const char* pszName, const void* const* pVal, int nFlags);

    extern long g_featureFlags_3b5e48;
    extern const char g_initStr_30c068[];
}

// src: guess - dynamic initializer setting feature flag bit 27 and registering atexit (host.dll:0x001bb0, 48 B)
int __cdecl InitFeatureBit27_001bb0() {
    volatile long& vflags = g_featureFlags_3b5e48; // volatile: shipped mov eax,[g]; bt eax,26 before Init_1edee0
    if (((vflags >> 26) & 1) == 0) {
        InitFeatureFlags_1edee0();
    }
    _InterlockedOr(&g_featureFlags_3b5e48, 0x08000000);
    return atexit(&AtexitDtor_2cc190);
}

extern const char g_initStr_30c068[];

struct CUtlString_0032d0 {
    void* m_pData;
    CUtlString_0032d0() : m_pData(nullptr) {}
    CUtlString_0032d0(const char* s) : m_pData(nullptr) {
        CUtlString_Set_2a22d0(this, s);
    }
};

struct UtlStringPair_0032d0 {
    CUtlString_0032d0 m_Name;
    CUtlString_0032d0 m_Desc;
    void* m_pReserved;
    int m_nType;
    uint16_t m_nFlags;
    uint16_t m_nPad;
    int m_nId;

    UtlStringPair_0032d0(const char* pszName, const char* pszDesc, int nType, uint16_t nFlags, int nId)
        : m_Name(pszName), m_Desc(pszDesc), m_pReserved(nullptr), m_nType(nType), m_nFlags(nFlags), m_nId(nId) {}
};

extern void* g_posMem_3ab3a8;

// src: str "position" (host.dll:0x0032d0, 109 B)
int __cdecl InitPositionEntry_0032d0() {
    UtlStringPair_0032d0* p = reinterpret_cast<UtlStringPair_0032d0*>(&g_posMem_3ab3a8);
    CUtlString_Set_2a22d0(&p->m_Name, "position");
    p->m_Desc.m_pData = nullptr;
    CUtlString_Set_2a22d0(&p->m_Desc, g_initStr_30c068);
    p->m_pReserved = nullptr;
    p->m_nType = 3;
    p->m_nFlags = 0;
    p->m_nId = 0x2a;
    return atexit(&AtexitDtor_2cc7b0);
}

struct KeyValueTableBase_2a4ca0 {
    int m_nCount;         // +0x00
    int m_nPad;           // +0x04
    void* m_pHead;        // +0x08
    void* m_pTail;        // +0x10

    KeyValueTableBase_2a4ca0() : m_nCount(0), m_pHead(nullptr), m_pTail(nullptr) {}
};

struct KeyValueTable_2a4ca0 : KeyValueTableBase_2a4ca0 {
    KeyValueTable_2a4ca0(const char* pszKey, const void* pValue);
};

// src: guess - tier1 keyed table single-entry constructor (host.dll:0x2a4ca0, 48 B)
KeyValueTable_2a4ca0::KeyValueTable_2a4ca0(const char* pszKey, const void* pValue) {
    Table_Insert_2a4d50(this, pszKey, &pValue, 1);
}
