#pragma once
// src: public SDK filesystem.h (IBaseFileSystem / IFileSystem), Source 2 layout: IFileSystem : IAppSystem, IBaseFileSystem
//      (the IBaseFileSystem sub-object is at +8). Slot evidence: server.dll:0x85f9f0 CBaseGameStats::StatsLog calls
//      Open through sub-object slot 2 (+0x10), Flush through sub-object slot 8 (+0x40) and FPrintf through primary
//      slot 38 (+0x130); ReadFile sub-object slot 14 / WriteFile slot 15 (work/src/client.dll/include/w249_filesystem.h,
//      whose IBaseFileSystem declaration list this repeats).
// Owner: i9c (2026-11-28). The game-side global `filesystem` is server.dll:0x12b5f90.
#include <stddef.h>
#include <stdint.h>

#include "appframework/iappsystem.h" // IAppSystem (11 slots)

class CUtlBuffer;
typedef void* FileHandle_t;
typedef void* (*FSAllocFunc_t)(const char* pszFilename, unsigned nBytes);
enum FileSystemSeek_t { FILESYSTEM_SEEK_HEAD = 0, FILESYSTEM_SEEK_CURRENT, FILESYSTEM_SEEK_TAIL };
#define FILESYSTEM_INVALID_HANDLE (FileHandle_t)0

// src: public SDK filesystem.h IFileSystem::KeyValuesPreloadType_t
enum KeyValuesPreloadType_t { TYPE_VMT, TYPE_SOUNDEMITTER, TYPE_SOUNDSCAPE, NUM_PRELOAD_TYPES };

// src: public SDK filesystem.h
enum PathTypeFilter_t { FILTER_NONE = 0, FILTER_CULLPACK = 1, FILTER_CULLNONPACK = 2 };
typedef unsigned int PathTypeQuery_t;

class IBaseFileSystem {
public:
    virtual int Read(void* pOutput, int size, FileHandle_t file) = 0;
    virtual int Write(void const* pInput, int size, FileHandle_t file) = 0;
    virtual FileHandle_t Open(const char* pFileName, const char* pOptions, const char* pathID = 0) = 0; // slot 2 (+0x10)
    virtual void Close(FileHandle_t file) = 0;
    virtual void Seek(FileHandle_t file, int pos, FileSystemSeek_t seekType) = 0;
    virtual unsigned int Tell(FileHandle_t file) = 0;
    virtual unsigned int Size(FileHandle_t file) = 0;
    virtual unsigned int Size(const char* pFileName, const char* pPathID = 0) = 0;
    virtual void Flush(FileHandle_t file) = 0; // slot 8 (+0x40)
    virtual bool Precache(const char* pFileName, const char* pPathID = 0) = 0;
    virtual bool FileExists(const char* pFileName, const char* pPathID = 0) = 0;
    virtual bool IsFileWritable(char const* pFileName, const char* pPathID = 0) = 0;
    virtual bool SetFileWritable(char const* pFileName, bool writable, const char* pPathID = 0) = 0;
    virtual long GetFileTime(const char* pFileName, const char* pPathID = 0) = 0;
    virtual bool ReadFile(const char* pFileName, const char* pPath, CUtlBuffer& buf, int nMaxBytes = 0, int nStartingByte = 0, FSAllocFunc_t pfnAlloc = NULL) = 0; // slot 14 (+0x70)
    virtual bool WriteFile(const char* pFileName, const char* pPath, CUtlBuffer& buf) = 0; // slot 15 (+0x78)
};

class KeyValues;
class IFileSystem : public IAppSystem, public IBaseFileSystem {
public:
    // primary vtable: IAppSystem 0..10, then the IFileSystem methods; only the evidenced ones are named
    virtual void FsSlot11() = 0; virtual void FsSlot12() = 0; virtual void FsSlot13() = 0; virtual void FsSlot14() = 0;
    virtual void FsSlot15() = 0; virtual void FsSlot16() = 0; virtual void FsSlot17() = 0; virtual void FsSlot18() = 0;
    virtual void FsSlot19() = 0; virtual void FsSlot20() = 0; 
    // slot 21 (+0xa8): public SDK; client.dll:0xbb183b passes (file, "GAME", buffer, 0x1000, 0, null); server.dll:0x792f20 passes ("scripts/weapon_manifest.txt", "GAME", buffer, 260, 0, null)
    virtual const char* RelativePathToFullPath(const char* pFileName, const char* pPathID, char* pLocalPath, int localPathBufferSize, PathTypeFilter_t pathFilter = FILTER_NONE, PathTypeQuery_t* pPathType = NULL) = 0;
    virtual void FsSlot22() = 0;
    virtual void FsSlot23() = 0; virtual void FsSlot24() = 0; virtual void FsSlot25() = 0; virtual void FsSlot26() = 0;
    virtual void FsSlot27() = 0;
    virtual void RemoveFile(char const* pRelativePath, const char* pathID = 0) = 0; // slot 28 (+0xe0) client.dll:0x180094
    virtual void FsSlot29() = 0;
    // slot 30 (+0xf0): public SDK name; client.dll:0x64d295 passes ("saves", "DEFAULT_WRITE_PATH") before it writes a file there
    virtual void CreateDirHierarchy(const char* path, const char* pathID = 0) = 0;
    virtual void FsSlot31() = 0; virtual void FsSlot32() = 0; virtual void FsSlot33() = 0; virtual void FsSlot34() = 0;
    virtual void FsSlot35() = 0; virtual void FsSlot36() = 0; virtual void FsSlot37() = 0;
    virtual int FPrintf(FileHandle_t file, const char* pFormat, ...) = 0; // slot 38 (+0x130)
    virtual void FsSlot39() = 0; virtual void FsSlot40() = 0; virtual void FsSlot41() = 0; virtual void FsSlot42() = 0;
    virtual void FsSlot43() = 0; virtual void FsSlot44() = 0; virtual void FsSlot45() = 0; virtual void FsSlot46() = 0;
    virtual void FsSlot47() = 0; virtual void FsSlot48() = 0; virtual void FsSlot49() = 0; virtual void FsSlot50() = 0;
    virtual void FsSlot51() = 0; virtual void FsSlot52() = 0; virtual void FsSlot53() = 0; virtual void FsSlot54() = 0;
    virtual void FsSlot55() = 0; virtual void FsSlot56() = 0; virtual void FsSlot57() = 0; virtual void FsSlot58() = 0;
    virtual void FsSlot59() = 0; virtual void FsSlot60() = 0; virtual void FsSlot61() = 0; virtual void FsSlot62() = 0;
    virtual void FsSlot63() = 0; virtual void FsSlot64() = 0; virtual void FsSlot65() = 0; virtual void FsSlot66() = 0;
    virtual void FsSlot67() = 0; virtual void FsSlot68() = 0; virtual void FsSlot69() = 0; virtual void FsSlot70() = 0;
    virtual void FsSlot71() = 0; virtual void FsSlot72() = 0; virtual void FsSlot73() = 0; virtual void FsSlot74() = 0;
    virtual void FsSlot75() = 0; virtual void FsSlot76() = 0; virtual void FsSlot77() = 0; virtual void FsSlot78() = 0;
    virtual void FsSlot79() = 0; virtual void FsSlot80() = 0; virtual void FsSlot81() = 0; virtual void FsSlot82() = 0;
    virtual void FsSlot83() = 0; virtual void FsSlot84() = 0; virtual void FsSlot85() = 0; virtual void FsSlot86() = 0;
    virtual void FsSlot87() = 0; virtual void FsSlot88() = 0;
    // slot 89 (+0x2c8): public SDK; client.dll:0x8081c0 passes (keys, 2, file name, "GAME") and tests the bool result
    virtual bool LoadKeyValues(KeyValues* head, KeyValuesPreloadType_t type, char const* filename, char const* pPathID = 0) = 0;
    virtual void FsSlot90() = 0; virtual void FsSlot91() = 0; virtual void FsSlot92() = 0; virtual void FsSlot93() = 0;
    virtual void FsSlot94() = 0; virtual void FsSlot95() = 0; virtual void FsSlot96() = 0; virtual void FsSlot97() = 0;
    virtual void FsSlot98() = 0;
    // slot 99 (+0x318): public SDK name, guess that it is this one; server.dll:0x948490 passes the buffers that
    // ReadFileEx allocated with bOptimalAlloc set (server.dll:0x9485c0)
    virtual void FreeOptimalReadBuffer(void* pBuffer) = 0;
};

extern IFileSystem* filesystem; // src: server.dll:0x12b5f90, client.dll:0x111bc20 (SDK global name)
