#pragma once
// Reconstructed Source 2 header: vpklib/packedstore.h (CPackedStore, CPackedStoreFileHandle).
// src: str "C:\buildworker\dac_rel_win64\build\src\vpklib\packedstore.cpp" (client.dll:0xc2ace0);
//      offsets verified in CPackedStore::CPackedStore (0xc25b00..0xc26aa0), ~CPackedStore (0xc26ab0..0xc272c0),
//      AddFile (0xc2741b..0xc27437), GetDataFileInfo (0xc299e9..0xc29c72), Reset/Init (0xc2a7c0), and OpenFile (0xc2aa50).
// Canonical recipe: area=tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0/bufferstring_growable.h"
#include "source2/tier0_fastmutex.h"
#include "source2/tier1/utlvector.h"
#include "utlblockmemory.h"

extern "C" __declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count); // src: imp:tier0.dll!_V_strncmp

// src: public/tier1/checksum_md5.h MD5Value_t (16 B; client.dll:0xc265b9..0xc2660a)
struct MD5Value_t {
    uint8_t bits[16];
};
static_assert(sizeof(MD5Value_t) == 0x10, "MD5Value_t size");

// src: imp:tier0.dll!??0CThreadRWLock_FastRead@@QEAA@_N@Z, ??1CThreadEvent@@QEAA@XZ, ??1CThreadSemaphore@@QEAA@XZ
//      (constructed at client.dll:0xc25b32, destroyed at 0xc27276..0xc27297; matches work/src/tus/querycache_lock.cpp)
class CThreadSyncObject {
public:
    __declspec(dllimport) ~CThreadSyncObject();
    __declspec(dllimport) bool Wait(uint32_t dwTimeout);

protected:
    void* m_hSyncObject;
    bool m_bCreatedHandle;
};

class CThreadSemaphore : public CThreadSyncObject {
public:
    __declspec(dllimport) ~CThreadSemaphore();
};

class CThreadEvent : public CThreadSyncObject {
public:
    __declspec(dllimport) CThreadEvent(bool fManualReset);
    __declspec(dllimport) ~CThreadEvent();
    __declspec(dllimport) bool Set();
};

class CThreadRWLock_FastRead {
public:
    __declspec(dllimport) CThreadRWLock_FastRead(bool bAllowRecursiveWrite); // guess: parameter name
    __declspec(dllimport) void UnlockWrite(const char* pFileName, int nLine);

protected:
    uint32_t m_nState;                 // +0x00 (guess: name)
    uint32_t m_nFlags;                 // +0x04 (guess: name)
    CThreadSemaphore m_ReadSemaphore;  // +0x08 (guess: name)
    CThreadEvent m_WriteEvent;         // +0x18 (guess: name)
    CThreadEvent m_ReadEvent;          // +0x28 (guess: name)
    uint32_t m_nWriterThreadId;        // +0x38
    int m_nWriteDepth;                 // +0x3c
};
static_assert(sizeof(CThreadRWLock_FastRead) == 0x40, "CThreadRWLock_FastRead size");

// src: public/vpklib/packedstore.h (VPK directory entry header)
struct CPackedStoreFileHeader_t {
    uint32_t m_nCRC;          // +0x00
    uint16_t m_nPreloadBytes; // +0x04
    uint16_t m_nChunkIndex;   // +0x06
    uint32_t m_nChunkOffset;  // +0x08
    uint32_t m_nFileSize;     // +0x0c
};
static_assert(sizeof(CPackedStoreFileHeader_t) == 0x10, "CPackedStoreFileHeader_t size");

class CPackedStore;

// src: public/vpklib/packedstore.h; fields and 0x40-byte layout verified in client.dll:0xc2aa50 (OpenFile)
struct CPackedStoreFileHandle {
    int32_t m_nFileNumber;                   // +0x00
    int32_t m_nFileOffset;                   // +0x04
    int32_t m_nFileSize;                     // +0x08
    int32_t m_nCurrentFileOffset;            // +0x0c
    const void* m_pMetaData;                 // +0x10
    uint16_t m_nMetaDataSize;                // +0x18
    CPackedStore* m_pOwner;                  // +0x20
    CPackedStoreFileHeader_t* m_pHeaderData; // +0x28
    void* m_pDirFileNamePtr;                 // +0x30
    bool m_bExcluded;                        // +0x38
};
static_assert(sizeof(CPackedStoreFileHandle) == 0x40, "CPackedStoreFileHandle size");

// src: client.dll:0xc25c53..0xc25c67 (ctor), 0xc26c24..0xc26c6c (~CPackedStore loops 1024 entries at +0x408, stride 0x40),
//      and 0xc2ace0 (ReadData).
struct CPackedStoreDataFileInfo {
    int32_t m_nFileNumber;    // +0x00 (-1 when unused; 0xc26c30; natural 8-byte alignment to +0x08)
    void* m_hFSFile;          // +0x08 (FileHandle_t; 0xc26c63, 0xc2ace0)
    void* m_hOSFile;          // +0x10 (OS handle, -1 when unused; 0xc25c57, 0xc2ace0)
    void* m_hOSFileHandle;    // +0x18 (Win32 HANDLE, init INVALID_HANDLE_VALUE at 0xc25c5f, CloseHandle at 0xc26c5d; guess: name)
    void* m_pFileMapping;     // +0x20 (ref-counted pointer, init nullptr at 0xc25c67, released at 0xc26c36..0xc26c51; guess: name)
    int32_t m_nCurrentOffset; // +0x28 (0xc2ace0; natural 8-byte alignment to +0x30 CThreadFastMutex)
    CThreadFastMutex m_Mutex; // +0x30 (0xc2ace0)
};
static_assert(sizeof(CPackedStoreDataFileInfo) == 0x40, "CPackedStoreDataFileInfo size");
static_assert(offsetof(CPackedStoreDataFileInfo, m_hFSFile) == 0x08, "CPackedStoreDataFileInfo::m_hFSFile");
static_assert(offsetof(CPackedStoreDataFileInfo, m_hOSFileHandle) == 0x18, "CPackedStoreDataFileInfo::m_hOSFileHandle");
static_assert(offsetof(CPackedStoreDataFileInfo, m_pFileMapping) == 0x20, "CPackedStoreDataFileInfo::m_pFileMapping");
static_assert(offsetof(CPackedStoreDataFileInfo, m_nCurrentOffset) == 0x28, "CPackedStoreDataFileInfo::m_nCurrentOffset");
static_assert(offsetof(CPackedStoreDataFileInfo, m_Mutex) == 0x30, "CPackedStoreDataFileInfo::m_Mutex");

// src: client.dll:0xc2b050 (splits VPK path into base name, directory path, and extension)
void SplitPackedStoreFileName(const char* pFileName, CBufferString& outBase, CBufferString& outPath, CBufferString& outExt);

// src: public/vpklib/packedstore.h; offsets verified in CPackedStore ctor (0xc25b00..0xc26aa0), ~CPackedStore (0xc26ab0),
//      AddFile (0xc2741b), GetDataFileInfo (0xc299e9), Reset/Init (0xc2a7c0), and OpenFile (0xc2aa50).
class CPackedStore {
public:
    CBufferStringGrowable<200> m_sFileBaseName;                         // +0x000 (0xc2a7e7, 0xc272bd)
    CBufferStringGrowable<200> m_sFullPathName;                         // +0x0d0 (0xc26ad9, 0xc2a808, 0xc272ac)
    CBufferStringGrowable<200> m_sWritePath;                            // +0x1a0 (0xc2729d, 0xc2b377; guess: name)
    int32_t m_nWriteChunkSize;                                          // +0x270 (0xc26a82, 0xc2741b)
    int32_t m_nWriteChunkIndex;                                         // +0x274 (0xc26a8c, 0xc27437)
    int32_t m_nEmbeddedDataOffset;                                      // +0x278 (0xc2a87a, 0xc2ace0)
    int32_t m_nMaxChunkSize;                                            // +0x27c (init 0x6400000 at 0xc2a880; guess: name)
    bool m_bReadOnly;                                                   // +0x280 (zeroed at 0xc2a7e0; guess: name)
    bool m_bUseOSFile;                                                  // +0x281 (written 0xc25d8c, tested 0xc29ab5; guess: name)
    void* m_pFileSystem;                                                // +0x288 (0xc26c6c, 0xc2ace0; IFileSystem*)
    CThreadRWLock_FastRead m_FileHandleLock;                            // +0x290 (0xc25b32, 0xc299e9..0xc29c72, 0xc27276..0xc27297; guess: name)
    void* m_pDirHashHead;                                               // +0x2d0 (0xc2a7d6, freed at 0xc26c9a; guess: name)
    void* m_pExtensionHashBuckets[15];                                  // +0x2d8 (zeroed 0xc2a836..0xc2a869, walked 0xc26b14; guess: name)
    CUtlVector<uint8_t> m_DirectoryData;                                // +0x350 (0xc271ff..0xc2723e)
    CUtlVector<uint8_t, CUtlBlockMemory<uint8_t, int>> m_StringPool;    // +0x368 (block-allocated pool freed at 0xc27186)
    MD5Value_t m_TreeChecksum;                                          // +0x380 (0xc265b9)
    MD5Value_t m_ChunkHashesChecksum;                                   // +0x390 (0xc265d9)
    MD5Value_t m_TotalFileChecksum;                                     // +0x3a0 (0xc265f9)
    int32_t m_nHighestChunkIndex;                                       // +0x3b0 (init -1 at 0xc2a7cc; guess: name)
    CUtlVector<uint8_t> m_ChunkMD5List;                                 // +0x3b8 (0xc2710f..0xc2714e; guess: name)
    CUtlVector<uint8_t> m_TreeMD5List;                                  // +0x3d0 (0xc27098..0xc270d7; guess: name)
    CUtlVector<uint8_t> m_ChunkHashes;                                  // +0x3e8 (0xc2a890, 0xc27021..0xc27060; guess: name)
    int32_t m_nDataFileCount;                                           // +0x400 (0xc2a88a; natural 8-byte alignment to +0x408; guess: name)
    CPackedStoreDataFileInfo m_FileHandles[1024];                       // +0x408 (1024 * 0x40 = 0x10000 B; 0xc26c24)
    CUtlVector<const char*> m_ExcludedNames;                            // +0x10408 (0xc2aa50, 0xc26cb8, 0xc26f71)
    CUtlVector<const char*> m_ExcludedDirs;                             // +0x10420 (freed via g_pMemAlloc at 0xc26d03; guess: name)
    CUtlVector<const char*> m_ExcludedExtensions;                       // +0x10438 (freed via g_pMemAlloc at 0xc26d43; guess: name)
    CUtlVector<bool> m_ExcludedIsPrefix;                                // +0x10450 (0xc2aa50, 0xc26d93)
    int32_t m_nOpenFileHandles;                                         // +0x10468 (checked > 0 at 0xc26acc; guess: name)

    CPackedStoreFileHeader_t* FindFileEntry(const char* pBaseName, const char* pPath, const char* pExt,
                                            uint8_t** ppMetaOut, void** ppDirFileOut);
    CPackedStoreFileHandle OpenFile(const char* pFileName); // src: client.dll:0xc2aa50 (643 B, 4-chunk chain)
};
static_assert(offsetof(CPackedStore, m_sFullPathName) == 0x0d0, "CPackedStore::m_sFullPathName");
static_assert(offsetof(CPackedStore, m_nWriteChunkSize) == 0x270, "CPackedStore::m_nWriteChunkSize");
static_assert(offsetof(CPackedStore, m_nEmbeddedDataOffset) == 0x278, "CPackedStore::m_nEmbeddedDataOffset");
static_assert(offsetof(CPackedStore, m_bUseOSFile) == 0x281, "CPackedStore::m_bUseOSFile");
static_assert(offsetof(CPackedStore, m_pFileSystem) == 0x288, "CPackedStore::m_pFileSystem");
static_assert(offsetof(CPackedStore, m_FileHandleLock) == 0x290, "CPackedStore::m_FileHandleLock");
static_assert(offsetof(CPackedStore, m_pDirHashHead) == 0x2d0, "CPackedStore::m_pDirHashHead");
static_assert(offsetof(CPackedStore, m_DirectoryData) == 0x350, "CPackedStore::m_DirectoryData");
static_assert(offsetof(CPackedStore, m_TreeChecksum) == 0x380, "CPackedStore::m_TreeChecksum");
static_assert(offsetof(CPackedStore, m_nHighestChunkIndex) == 0x3b0, "CPackedStore::m_nHighestChunkIndex");
static_assert(offsetof(CPackedStore, m_FileHandles) == 0x408, "CPackedStore::m_FileHandles");
static_assert(offsetof(CPackedStore, m_ExcludedNames) == 0x10408, "CPackedStore::m_ExcludedNames");
static_assert(offsetof(CPackedStore, m_ExcludedIsPrefix) == 0x10450, "CPackedStore::m_ExcludedIsPrefix");
static_assert(offsetof(CPackedStore, m_nOpenFileHandles) == 0x10468, "CPackedStore::m_nOpenFileHandles");
