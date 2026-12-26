#pragma once
// src: RTTI (.?AVCFlexSceneFileManager@@, .?AVCAutoGameSystem@@, .?AVIGameSystem@@,
//      .?AVIFlexSceneFileManager@@ in client.dll)
//      str "phonemes" @ 0xe279e8, "phonemes_weak" @ 0xe94270, "phonemes_strong" @ 0xe94260
// Canonical Source 2 CFlexSceneFileManager header (reads entity_common.h & tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"
#include "tier0_memalloc.h"
#ifdef SOURCE2_FLEX_SCENE_FILE_DICT // the real member type; the deleting destructor (client.dll:0x890450) does not match with it yet
#include "tier1/utldict.h"
#endif

// CAutoGameSystem (0x10: vtable + m_pName) is declared by entity_common.h.

class IFlexSceneFileManager {
public:
    virtual void* FindOrAddFile(void* pOwner, const char* pszFileName, bool bAllowLoad) = 0; // slot 0 (+0x00)
};
static_assert(sizeof(IFlexSceneFileManager) == 0x08, "IFlexSceneFileManager size");

struct CFlexFileKeyPair {
    const char* m_pszKey; // +0x00
    void* m_pFileData;    // +0x08
};
static_assert(sizeof(CFlexFileKeyPair) == 0x10, "CFlexFileKeyPair size");

struct CFlexFileTreeNode {
    int32_t m_Left;          // +0x00
    int32_t m_Right;         // +0x04
    int32_t m_Parent;        // +0x08
    int32_t m_Tag;           // +0x0c
    CFlexFileKeyPair m_Data; // +0x10..+0x20
};
static_assert(sizeof(CFlexFileTreeNode) == 0x20, "CFlexFileTreeNode size");

struct CFlexFileMap {
    bool (*m_pfnLess)(const CFlexFileKeyPair&, const CFlexFileKeyPair&); // +0x00 (CFlexSceneFileManager +0x20)
    CFlexFileTreeNode* m_pElements;                                      // +0x08 (+0x28)
    int32_t m_nAllocationCount;                                          // +0x10 (+0x30)
    int32_t m_nGrowSize;                                                 // +0x14 (+0x34)
    int32_t m_Root;                                                      // +0x18 (+0x38)
    int32_t m_NumElements;                                               // +0x1c (+0x3c)
    int32_t m_FirstFree;                                                 // +0x20 (+0x40)
    int32_t m_LastAlloc;                                                 // +0x24 (+0x44)
    void* m_pElementsMirror;                                             // +0x28 (+0x48)

    void ClearEntries(); // src: client.dll:0x6b0b70
    void RemoveAll();    // src: client.dll:0x126d30

    ~CFlexFileMap() {
        ClearEntries();
        RemoveAll();
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pElements) {
                g_pMemAlloc->Free(m_pElements);
                m_pElements = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(sizeof(CFlexFileMap) == 0x30, "CFlexFileMap size");

class CFlexSceneFileManager : public CAutoGameSystem, public IFlexSceneFileManager {
public:
    void* m_pFlexReserved; // +0x18
#ifdef SOURCE2_FLEX_SCENE_FILE_DICT
    CUtlDict<void*, int> m_FileList; // +0x20..+0x50 SDK name
#else
    CFlexFileMap m_Files;  // +0x20..+0x50
#endif

    CFlexSceneFileManager();
    void Shutdown() override;                              // src: server.dll:0x948490, client.dll:0x890120
    virtual void v39();                                    // slot 39 (+0x138)
    virtual bool LoadAllSceneFiles(const char* pszSubDir); // slot 40 (+0x140)

    bool InitFlexFiles();
    void* FindOrAddFile(void* pOwner, const char* pszFileName, bool bAllowLoad) override;
};
#ifdef SOURCE2_FLEX_SCENE_FILE_DICT
static_assert(offsetof(CFlexSceneFileManager, m_FileList) == 0x20, "CFlexSceneFileManager::m_FileList");
#else
static_assert(offsetof(CFlexSceneFileManager, m_Files) == 0x20, "CFlexSceneFileManager::m_Files");
#endif
static_assert(sizeof(CFlexSceneFileManager) == 0x50, "CFlexSceneFileManager size");
