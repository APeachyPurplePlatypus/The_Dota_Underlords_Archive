#pragma once
// src: RTTI (.?AVCPrecacheGameSystem@@, .?AVCAutoGameSystem@@, .?AVIGameSystem@@, .?AVCUtlSlot@@,
//            .?AVCGameNetworkStringTables@@, .?AVIGameNetworkStringTables@@ in server.dll & client.dll);
//      disasm server.dll:0x915950 / client.dll:0x87e150 (284 B, 3 ch x2),
//             server.dll:0x75b870 (177 B, 3 ch), client.dll:0x71b7f0 (244 B, 3 ch);
//      reads frozen source2/client_flexscene.h read-only.
// Canonical Source 2 CPrecacheGameSystem & CGameNetworkStringTables header.

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/client_flexscene.h"
#include "tier1/utlsignalslot.h"
#include "tier1/utlsymbol.h"

class CUtlString;
template <class T, class A> class CUtlVector;

// ---- CPrecacheGameSystem (284 B, 3 ch x2) ----
struct CPrecacheStringElem {
    char* m_pString; // +0x00

    void Purge(); // src: server.dll:0xbdd1b0, client.dll:0xaf4d00

    // noinline: matches inlined ~CUtlString element destruction inside CPrecacheGameSystem::Shutdown
    __forceinline ~CPrecacheStringElem() {
        if (m_pString) {
            Purge();
        }
    }
};
static_assert(sizeof(CPrecacheStringElem) == 0x08, "CPrecacheStringElem size");

struct CPrecacheUtlMemory {
    CPrecacheStringElem* m_pMemory; // +0x00
    int32_t m_nAllocationCount;     // +0x08
    int32_t m_nGrowSize;            // +0x0c

    // noinline: matches inlined ~CUtlMemory double-Purge inside CPrecacheGameSystem::Shutdown
    __forceinline ~CPrecacheUtlMemory() { Purge(); }

    // noinline: matches inlined CUtlMemory::Purge inside CPrecacheGameSystem::Shutdown
    __forceinline void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CPrecacheStringList {
    int32_t m_Size;              // +0x00
    CPrecacheUtlMemory m_Memory; // +0x08

    // noinline: matches inlined ~CUtlVector<CUtlString> inside CPrecacheGameSystem::Shutdown
    __forceinline ~CPrecacheStringList() {
        for (int i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~CPrecacheStringElem();
        }
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CPrecacheStringList) == 0x18, "CPrecacheStringList size");

class CPrecacheGameSystem : public CAutoGameSystem, public CUtlSlot {
public:
    uint64_t m_nManifestHandle;          // +0x48
    uint32_t m_nListCount = {};               // +0x50
    CUtlMemory<CPrecacheStringList*> m_ppLists{0, 32}; // +0x58
    CUtlSymbolTable m_Map{0, 32, true}; // +0x68

    // src: RTTI - server.dll vtable 0xf6f6c0, factory 0x933a60.
    ~CPrecacheGameSystem() override;
    void SetGameSystemGlobal(IGameSystem*) override;
    void Shutdown() override;            // src: server.dll:0x915950, client.dll:0x87e150 (284 B, 3 ch x2)
    // src: guess - recursively finds files matching pszSearchExt under pszDirectory and appends them with pszTargetExt (server.dll:0x915a70, client.dll:0x87e3c0)
    void BuildDirectoryPrecacheList(const char* pszDirectory, const char* pszSearchExt, const char* pszTargetExt, CUtlVector<CUtlString, CUtlMemory<CUtlString, int>>* pOutList, bool bSubDir);
};
static_assert(offsetof(CPrecacheGameSystem, m_nListCount) == 0x50, "CPrecacheGameSystem::m_nListCount");
static_assert(offsetof(CPrecacheGameSystem, m_ppLists) == 0x58, "CPrecacheGameSystem::m_ppLists");
static_assert(sizeof(CPrecacheGameSystem) == 0xe8, "precache system size");
static_assert(offsetof(CPrecacheGameSystem, m_Map) == 0x68, "CPrecacheGameSystem::m_Map");

// ---- CGameNetworkStringTables (475 B 6 ch x2, 177 B server 3 ch, 244 B client 3 ch) ----
struct CNetworkStringTableInstalledDelegate {
    void* m_pObject;
    void (*m_pMethod)(void*, const char*, class INetworkStringTable*);

    CNetworkStringTableInstalledDelegate() = default;
    CNetworkStringTableInstalledDelegate& operator=(const CNetworkStringTableInstalledDelegate& other) {
        m_pMethod = other.m_pMethod;
        m_pObject = other.m_pObject;
        return *this;
    }
};
static_assert(sizeof(CNetworkStringTableInstalledDelegate) == 0x10, "CNetworkStringTableInstalledDelegate size");

struct CNetworkStringTableChangedDelegate {
    void* m_pObject;
    void* m_pMethod;

    CNetworkStringTableChangedDelegate() = default;
    CNetworkStringTableChangedDelegate(const CNetworkStringTableChangedDelegate& other) {
        m_pMethod = other.m_pMethod;
        m_pObject = other.m_pObject;
    }
    CNetworkStringTableChangedDelegate& operator=(const CNetworkStringTableChangedDelegate& other) {
        m_pMethod = other.m_pMethod;
        m_pObject = other.m_pObject;
        return *this;
    }
};
static_assert(sizeof(CNetworkStringTableChangedDelegate) == 0x10, "CNetworkStringTableChangedDelegate size");

class INetworkStringTable {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    // slot 7 (+0x38): server.dll:0x93bd76; public SDK networkstringtabledefs.h
    virtual int AddString(bool bIsServer, const char* pszValue, int nLength = -1, const void* pUserData = nullptr);
    // slot 8 (+0x40): server.dll:0xb15b06, client.dll:0xa6ac96; public SDK networkstringtabledefs.h
    virtual const char* GetString(int32_t nStringNumber, void* pUserData = nullptr);
    virtual void v09(); virtual void v10(); virtual void v11();
    virtual void SetStringChangedCallback(CNetworkStringTableChangedDelegate callback, bool bReload); // slot 12 (+0x60)
    virtual void SetAllowClientSideAddString(bool bAllow);                                            // slot 13 (+0x68)
};

class INetworkStringTableContainer {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual INetworkStringTable* CreateStringTable(
        const char* pszTableName,
        int32_t nUserDataFixedSize,
        int32_t nUserDataSizeBits,
        uint32_t nFlags);                                             // slot 12 (+0x60)
    virtual void v13();
    virtual INetworkStringTable* FindTable(const char* pszTableName); // slot 14 (+0x70)
};

extern INetworkStringTableContainer* g_pNetworkStringTableContainer; // src: server.dll:0x1253da0, client.dll:0x111b620

struct CNetworkStringTableName {
    char* m_pString; // +0x00

    CNetworkStringTableName() : m_pString(nullptr) {}
    void Purge(); // src: server.dll:0xbdd1b0, client.dll:0xaf4d00
    CNetworkStringTableName& operator=(const CNetworkStringTableName& other); // src: server.dll:0xbdc6f0

    // forceinline: matches inlined ~CUtlString inside CGameNetworkStringTables::Init
    __forceinline ~CNetworkStringTableName() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
};
static_assert(sizeof(CNetworkStringTableName) == 0x08, "CNetworkStringTableName size");

struct CNetworkStringTableDesc {
    CNetworkStringTableName m_sName;                                              // +0x00
    INetworkStringTable** m_ppTableOut;                                           // +0x08
    CNetworkStringTableInstalledDelegate m_InstalledCallback;                     // +0x10..+0x20
    CNetworkStringTableChangedDelegate m_ChangedCallback;                         // +0x20..+0x30
    uint32_t m_nFlags;                                                            // +0x30
    int32_t m_nUserDataFixedSize;                                                 // +0x34
    int32_t m_nUserDataSizeBits;                                                  // +0x38

    const char* GetName() const { return m_sName.Get(); }
};
static_assert(offsetof(CNetworkStringTableDesc, m_nFlags) == 0x30, "CNetworkStringTableDesc::m_nFlags");
static_assert(sizeof(CNetworkStringTableDesc) == 0x40, "CNetworkStringTableDesc size");

struct CNetworkStringTableDescMemory {
    CNetworkStringTableDesc* m_pMemory; // +0x00
    int32_t m_nAllocationCount;         // +0x08
    int32_t m_nGrowSize;                // +0x0c

    CNetworkStringTableDescMemory() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}

    // noinline: matches inlined ~CUtlMemory double-Purge inside CGameNetworkStringTables::Init
    __forceinline ~CNetworkStringTableDescMemory() { Purge(); }

    // noinline: matches inlined CUtlMemory::Purge inside CGameNetworkStringTables::Init
    __forceinline void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CNetworkStringTableDescVector {
    int32_t m_Size;                          // +0x00
    CNetworkStringTableDescMemory m_Memory;  // +0x08

    CNetworkStringTableDescVector() : m_Size(0), m_Memory() {}

    // forceinline: matches inlined ~CUtlVector inside CGameNetworkStringTables::Init
    __forceinline ~CNetworkStringTableDescVector() {
        for (int i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~CNetworkStringTableDesc();
        }
        m_Size = 0;
        m_Memory.Purge();
    }

    void InsertMultipleBefore(int32_t elem, int32_t num); // src: server.dll:0x77a040, client.dll:0x733220

    void SetCount(int32_t count) {
        int32_t delta = count - m_Size;
        if (delta > 0) {
            InsertMultipleBefore(m_Size, delta);
        } else if (delta < 0) {
            int32_t removeCount = -delta;
            for (int32_t i = m_Size - removeCount; i < m_Size; ++i) {
                m_Memory.m_pMemory[i].~CNetworkStringTableDesc();
            }
            m_Size -= removeCount;
        }
    }

    void CopyArray(const CNetworkStringTableDesc* pArray, int32_t size) {
        SetCount(size);
        if (pArray) {
            for (int32_t i = 0; i < size; ++i) {
                m_Memory.m_pMemory[i] = pArray[i];
            }
        }
    }
};
static_assert(sizeof(CNetworkStringTableDescVector) == 0x18, "CNetworkStringTableDescVector size");

class IStringTableRegistrationHost {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void BuildNetworkStringTableDescs(CNetworkStringTableDescVector* pOutTables); // slot 29 (+0xe8)
};

extern IStringTableRegistrationHost* g_pStringTableRegistrationHost; // src: server.dll:0x12a88d0, client.dll:0x1183018

class IGameNetworkStringTables {
public:
    virtual ~IGameNetworkStringTables();
};

class CGameNetworkStringTables : public IGameNetworkStringTables {
public:
    CNetworkStringTableDescVector m_Tables; // +0x08..+0x20
    bool m_bInitialized;                    // +0x20

    bool Init();                                 // src: server.dll:0x75b690, client.dll:0x71b610 (475 B, 6 ch x2)
    void CreateStringTables();                   // src: server.dll:0x75b870 (177 B, 3 ch)
    void InstallStringTables(bool bReload);      // src: client.dll:0x71b7f0 (244 B, 3 ch)
};
static_assert(offsetof(CGameNetworkStringTables, m_Tables) == 0x08, "CGameNetworkStringTables::m_Tables");
static_assert(offsetof(CGameNetworkStringTables, m_bInitialized) == 0x20, "CGameNetworkStringTables::m_bInitialized");
