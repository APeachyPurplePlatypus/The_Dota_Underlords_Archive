// src: cls CNetworkSerializerBindingBuildFilter (server.dll:0xb3e200, 189 B, 2-DLL twin)
#include <stdint.h>
#include <string.h>

struct FieldTypeDesc_t {
    void* m_pReserved[11];
    void* m_pResult; // +0x58
};

class ISchemaTypeBinding {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual FieldTypeDesc_t* GetDesc() = 0; // +0x10
};

class CSchemaLookupSystem {
public:
    ISchemaTypeBinding* FindType(const char* pName); // src: server.dll:0xb26370
};

extern CSchemaLookupSystem* g_pSchemaLookup; // src: server.dll:0x12538a0

struct NameAlias_t {
    const char* m_pszFrom;  // +0x00
    const char* m_pszTo;    // +0x08
};

struct ClassInfoNode_t;

struct BaseClassLink_t {
    uint64_t m_Reserved[3];
    ClassInfoNode_t* m_pBaseClass; // +0x18
};

struct ClassInfoNode_t {
    uint64_t m_Reserved00[5];
    NameAlias_t* m_pAliases;       // +0x28
    uint64_t m_Reserved30;         // +0x30
    BaseClassLink_t* m_pBaseLink;  // +0x38
};

struct FieldDesc_t {
    uint64_t m_Reserved00;
    const char* m_pszName;         // +0x08
};

class CNetworkSerializerBindingBuildFilter {
public:
    uint64_t m_Reserved00;
    ClassInfoNode_t* m_pClass;     // +0x08

    void* ResolveBinding(void* pUnused, FieldDesc_t* pDefault) const;
};

void* CNetworkSerializerBindingBuildFilter::ResolveBinding(void* pUnused, FieldDesc_t* pDefault) const {
    (void)pUnused;
    const char* pszName = pDefault->m_pszName ? pDefault->m_pszName : "";
    for (ClassInfoNode_t* pCls = m_pClass; pCls; pCls = pCls->m_pBaseLink ? pCls->m_pBaseLink->m_pBaseClass : nullptr) {
        NameAlias_t* pAlias = pCls->m_pAliases;
        if (pAlias) {
            while (pAlias->m_pszFrom) {
                if (strcmp(pszName, pAlias->m_pszFrom) == 0) {
                    const char* pszTarget = pAlias->m_pszTo;
                    if (*pszTarget == 'C')
                        ++pszTarget;
                    return g_pSchemaLookup->FindType(pszTarget)->GetDesc()->m_pResult;
                }
                ++pAlias;
            }
        }
    }
    return pDefault;
}
