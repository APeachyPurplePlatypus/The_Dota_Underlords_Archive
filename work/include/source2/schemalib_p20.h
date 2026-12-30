#pragma once
// src: str "C:\buildworker\dac_rel_win64\build\src\schemalib\schemaclassinfo.cpp",
//          "CSchemaClassInfo::ReportClassError", "MClassHasCustomAlignedNewDelete",
//          "Not safe to 'new' this class due to alignment requirements",
//          "Cannot allocate abstract class", "Cannot construct abstract class",
//          "Cannot destruct abstract class", "Cannot deduce for class",
//          "[RESPONSELIB] %s\n", "(null)";
//      imp:tier0.dll!Warning, imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!LOG_GENERAL,
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log,
//      imp:tier0.dll!Plat_ShouldCollectMiniDumpsForFatalErrors, imp:tier0.dll!GetDefaultMiniDumpTypeFlags,
//      imp:tier0.dll!InvokeMiniDumpHandler, imp:tier0.dll!Plat_ExitProcess.
// Standalone Source 2 schemalib / responselib / resource-handle header
// (reads frozen tier1/utlbuffer.h, tier1/utlmemory.h, and tier0_memalloc.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero ODR duplicates, zero wave suffixes).

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlleanvector.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

// ---------------------------------------------------------------------------
// 1. CResourceBindingHandle::~CResourceBindingHandle (server:0xbd8380 / client:0xbf5240, 72 B x 2)
// ---------------------------------------------------------------------------
class IFileSystemHandles {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void ReleaseHandle(void* hResource); // slot 3 (+0x18)
};

class IFileSystemPrimary {
public:
    virtual void v00();
};

class CFileSystemPair : public IFileSystemPrimary, public IFileSystemHandles {
};

extern CFileSystemPair* g_pGameFileSystem; // src: server.dll:0x12b5f90, client.dll:0x118e7b8 (the second global with VFileSystem017). guess: name

class IResourceBindingSubObject {
public:
    virtual ~IResourceBindingSubObject();
};

class CResourceBindingHandle {
public:
    ~CResourceBindingHandle();

    void* m_hResource;                      // +0x00
    IResourceBindingSubObject* m_pSubObj;   // +0x08
};
static_assert(sizeof(CResourceBindingHandle) == 0x10, "CResourceBindingHandle size");

// ---------------------------------------------------------------------------
// 2. CResponseSystemLogger::Warning (server:0xbd9480 / client:0xbf5290, 136 B x 2)
// ---------------------------------------------------------------------------
struct CResponseLibBuffer : public CUtlBuffer {
    CResponseLibBuffer(int growSize, int initSize, int nFlags)
        : CUtlBuffer(growSize, initSize, nFlags) {}

    void VPrintf(const char* pszFormat, va_list args); // src: server.dll:0xbecb50
};

class CResponseSystemLogger {
public:
    // src: server.dll:0x6eba04..0x6eba22 (calls ResponseWarning then ~CResourceBindingHandle and operator delete(p, 0x10))
    CResourceBindingHandle m_Handle; // +0x00 (sizeof 0x10)
    void ResponseWarning(const char* pszFormat, ...);
};
static_assert(sizeof(CResponseSystemLogger) == 0x10, "CResponseSystemLogger size");

// ---------------------------------------------------------------------------
// 4. SchemaMetadataList_t, CSchemaClassInfo, CSchemaEnumInfo
//    server:0xbd9ad0..0xbd9ec0, 0xbda590 <-> client:0xbf56d0..0xbf5a80, 0xbf6150
// ---------------------------------------------------------------------------
struct SchemaMetadataEntry_t {
    const char* m_pszName; // +0x00
    void* m_pValue;        // +0x08
};
static_assert(sizeof(SchemaMetadataEntry_t) == 0x10, "SchemaMetadataEntry_t size");

struct SchemaMetadataList_t {
    int32_t m_nCount;                         // +0x00
    const SchemaMetadataEntry_t* m_pEntries;  // +0x08

    __declspec(noinline) // noinline: shipped calls server.dll:0xbda590 / client.dll:0xbf6150
    bool HasMetadata(const char* pszName) const;
};
static_assert(offsetof(SchemaMetadataList_t, m_pEntries) == 0x08, "SchemaMetadataList_t::m_pEntries");
static_assert(sizeof(SchemaMetadataList_t) == 0x10, "SchemaMetadataList_t size");

class CSchemaClassInfo;

struct SchemaBaseClassInfo_t {
    uint32_t m_nOffset;               // +0x00
    const CSchemaClassInfo* m_pClass; // +0x08
};
static_assert(offsetof(SchemaBaseClassInfo_t, m_pClass) == 0x08, "SchemaBaseClassInfo_t::m_pClass");
static_assert(sizeof(SchemaBaseClassInfo_t) == 0x10, "SchemaBaseClassInfo_t size");

typedef void* (*SchemaClassHelperFn_t)(int32_t eOp, void* pMem, void* pArg);

class CSchemaClassInfo {
public:
    const char* GetName() const; // src: server.dll:0x0951a0

    void* AllocateInstance() const;
    bool CannotBeAllocated() const { return !m_bCanBeAllocated; } // guess: name; inlined in server.dll:0xc5f80
    void* ConstructInPlace(void* pMem) const;
    void* DeduceForClass(void* pMem) const;
    void* DestructInPlace(void* pMem) const;

    bool HasMetadata(const char* pszName, int32_t eSearchMode, const CSchemaClassInfo* pStopAt) const; // src: server:0xbd9c80 / client:0xbf5840

    __declspec(noreturn) __declspec(noinline) // noinline: called from Allocate/Construct/Destruct/Deduce (server:0xbd9d40 / client:0xbf5900)
    void ReportClassError(const char* pszMsg) const;

    CSchemaClassInfo* m_pNext;                      // +0x00
    const char* m_pszName;                          // +0x08
    const char* m_pszProjectName;                   // +0x10
    int32_t m_nSize;                                // +0x18
    uint16_t m_nFieldCount;                         // +0x1c
    uint16_t m_nStaticFieldCount;                   // +0x1e
    uint16_t m_nStaticMetadataCount;                // +0x20
    uint8_t m_nAlignOf;                             // +0x22
    uint8_t m_nBaseClassCount;                      // +0x23
    uint16_t m_nMultipleInheritanceDepth;           // +0x24
    uint16_t m_nSingleInheritanceDepth;             // +0x26
    void* m_pFields;                                // +0x28
    void* m_pStaticFields;                          // +0x30
    const SchemaBaseClassInfo_t* m_pBaseClasses;    // +0x38
    void* m_pFieldMetadataOverrides;                // +0x40
    const SchemaMetadataEntry_t* m_pStaticMetadata; // +0x48
    void* m_pTypeScope;                             // +0x50
    void* m_pSchemaType;                            // +0x58
    union {
        uint64_t m_nClassFlags;                     // +0x60
        struct {
            uint32_t m_nClassFlags0 : 7;
            uint32_t m_bCanBeAllocated : 1;         // guess: name; server.dll:0xc6022
        };
    };
    SchemaClassHelperFn_t m_pfnHelper;              // +0x68
};
static_assert(offsetof(CSchemaClassInfo, m_nSize) == 0x18, "CSchemaClassInfo::m_nSize");
static_assert(offsetof(CSchemaClassInfo, m_nStaticMetadataCount) == 0x20, "CSchemaClassInfo::m_nStaticMetadataCount");
static_assert(offsetof(CSchemaClassInfo, m_nAlignOf) == 0x22, "CSchemaClassInfo::m_nAlignOf");
static_assert(offsetof(CSchemaClassInfo, m_nBaseClassCount) == 0x23, "CSchemaClassInfo::m_nBaseClassCount");
static_assert(offsetof(CSchemaClassInfo, m_pBaseClasses) == 0x38, "CSchemaClassInfo::m_pBaseClasses");
static_assert(offsetof(CSchemaClassInfo, m_pStaticMetadata) == 0x48, "CSchemaClassInfo::m_pStaticMetadata");
static_assert(offsetof(CSchemaClassInfo, m_pfnHelper) == 0x68, "CSchemaClassInfo::m_pfnHelper");

struct SchemaEnumeratorInfo_t {
    const char* m_pszName;                          // +0x00
    int64_t m_nValue;                               // +0x08
    int32_t m_nStaticMetadataCount;                 // +0x10
    const SchemaMetadataEntry_t* m_pStaticMetadata; // +0x18
};
static_assert(sizeof(SchemaEnumeratorInfo_t) == 0x20, "SchemaEnumeratorInfo_t size");

class CSchemaEnumInfo {
public:
    const SchemaEnumeratorInfo_t* FindEnumerator(const char* pszName) const;

    CSchemaEnumInfo* m_pNext;                       // +0x00
    const char* m_pszName;                          // +0x08
    const char* m_pszProjectName;                   // +0x10
    uint8_t m_nSize;                                // +0x18
    uint8_t m_nAlignment;                           // +0x19
    uint16_t m_nFlags;                              // +0x1a
    uint16_t m_nEnumeratorCount;                    // +0x1c
    uint16_t m_nStaticMetadataCount;                // +0x1e
    const SchemaEnumeratorInfo_t* m_pEnumerators;   // +0x20
};
static_assert(offsetof(CSchemaEnumInfo, m_nEnumeratorCount) == 0x1c, "CSchemaEnumInfo::m_nEnumeratorCount");
static_assert(offsetof(CSchemaEnumInfo, m_pEnumerators) == 0x20, "CSchemaEnumInfo::m_pEnumerators");
