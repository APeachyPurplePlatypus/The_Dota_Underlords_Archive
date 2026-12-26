#pragma once
// src: build 552 libschemasystem.dylib CSchemaSystem (39 slots, RTTI verified) + public Source 2 SDK
//      public/schemasystem/schemasystem.h ("SchemaSystem_001").
//      Build-552 slot anchors verified in libschemasystem.dylib:
//        slot 11 (+0x58): GlobalTypeScope() (0 args)
//        slot 12 (+0x60): FindOrCreateTypeScopeForModule(const char*, const char**)
//        slot 13 (+0x68): FindTypeScopeForModule(const char*, const char**)  [10 blocked server.dll fns / 26 KB]
//        slot 16 (+0x80): ScopedNameForClass ("%s%s%s")
//        slot 18 (+0x90): ScopedNameForEnum ("%s%s%s")
//        slot 20 (+0xa0): LoadSchemaDataForModules ("InstallSchemaBindings")
//        slot 21 (+0xa8): GetClassModuleName ("<No schema binary for binding>")

#include <stdint.h>
#include "iapp_system.h"

class CSchemaClassInfo;
class CSchemaEnumInfo;
class CSchemaType;

// src: public Source 2 SDK schemasystem.h (slot order); server.dll:0x1a2fda
class CSchemaSystemTypeScope {
public:
    virtual void InstallSchemaClassBinding(const char* pszModuleName, CSchemaClassInfo* pClassInfo) = 0; // slot 0
    virtual void InstallSchemaEnumBinding(const char* pszModuleName, CSchemaEnumInfo* pEnumInfo) = 0;    // slot 1
    virtual CSchemaClassInfo* FindDeclaredClass(const char* pszClassName) = 0;                           // slot 2 (+0x10)
    virtual CSchemaEnumInfo* FindDeclaredEnum(const char* pszEnumName) = 0;                              // slot 3 (+0x18)
    virtual void Unknown4() = 0;
    // slots 5 to 12 as in ISchemaSystemTypeScope (schemasystem/schemasystem.h), the other view of this class
    virtual CSchemaType* Type_Builtin(int32_t eBuiltin) = 0;                                             // slot 5 (+0x28)
    virtual CSchemaType* Type_Ptr(CSchemaType* pElementType) = 0;                                        // slot 6 (+0x30)
    virtual void Unknown7() = 0;
    virtual void Unknown8() = 0;
    virtual void Unknown9() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown11() = 0;
    virtual CSchemaType* Type_DeclaredClass(const char* pszClassName) = 0;                               // slot 12 (+0x60)
};
class CBufferString;

class ISchemaSystem : public IAppSystem {
public:
    virtual CSchemaSystemTypeScope* GlobalTypeScope() = 0;                                                                      // slot 11 (+0x58)
    virtual CSchemaSystemTypeScope* FindOrCreateTypeScopeForModule(const char* pszModuleName, const char** ppszBinding = nullptr) = 0; // slot 12 (+0x60)
    virtual CSchemaSystemTypeScope* FindTypeScopeForModule(const char* pszModuleName) = 0; // slot 13 (+0x68); server.dll:0x1a2fca passes the module only
    virtual CSchemaSystemTypeScope* GetTypeScopeForBinding(uint8_t eTypeScope, const char* pszModuleName, const char** ppszBinding = nullptr) = 0; // slot 14 (+0x70)
    virtual void* FindClassByScopedName(const char* pszScopedName) = 0;                                                         // slot 15 (+0x78)
    virtual void ScopedNameForClass(const CSchemaClassInfo* pClassInfo, CBufferString& scopedName) = 0;                         // slot 16 (+0x80)
    virtual void* FindEnumByScopedName(const char* pszScopedName) = 0;                                                          // slot 17 (+0x88)
    virtual void ScopedNameForEnum(const CSchemaEnumInfo* pEnumInfo, CBufferString& scopedName) = 0;                            // slot 18 (+0x90)
    virtual void FindDescendentsOfClass(const CSchemaClassInfo* pClassInfo, int nMode, void* pDescendents, bool bUnk) = 0;      // slot 19 (+0x98)
    virtual void LoadSchemaDataForModules(const char** ppszModules, int nModules) = 0;                                          // slot 20 (+0xa0)
    virtual const char* GetClassModuleName(const CSchemaClassInfo* pClassInfo) = 0;                                             // slot 21 (+0xa8)
};

extern ISchemaSystem* g_pSchemaSystem; // src: server.dll:0x1254350
