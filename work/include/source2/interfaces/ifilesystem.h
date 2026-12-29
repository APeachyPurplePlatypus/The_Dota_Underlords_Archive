#pragma once
// The file system interface of the shipped Windows client and server ("VFileSystem017").
// src: every named slot has the address of a shipped call; names from the public Source 2 SDK public/filesystem.h.
// A slot with "macOS:" has the name of that position in the build 552 libfilesystem_stdio.dylib (CFileSystem_Stdio, 184
// slots, RTTI and strings). It is only a lead: the Windows table differs (RemoveFile is slot 24 there and slot 28 here,
// the Find functions are one slot later here).
// The same interface is described by source2/filesystem.h, saverestore_filesystem.h and flexscene_filesystem.h.

#include <stdint.h>
#include "iapp_system.h"

typedef void* FileHandle_t;
struct FileFindHandle_t; // 16 bytes: the file system and its handle; src: client.dll:0x65f3bc, 0x65f40c
class CUtlBuffer;
class CBufferString;

class IFileSystem : public IAppSystem {
public:
    virtual void FsSlot11() = 0;
    virtual void FsSlot12() = 0;
    virtual void FsSlot13() = 0;
    virtual void FsSlot14() = 0;
    virtual void FsSlot15() = 0;
    virtual void FsSlot16() = 0;
    virtual void FsSlot17() = 0;
    virtual void FsSlot18() = 0;
    virtual void FsSlot19() = 0;
    virtual void FsSlot20() = 0;
    // MSVC reverses overloaded virtuals of the same name in the vtable: declaring CBufferString& before char*
    // places the char* overload at slot 21 (+0xa8) and the CBufferString& overload at slot 22 (+0xb0).
    // slot 22 (+0xb0): the CBufferString form of the SDK function. src: server.dll:0xbff2f6. guess: the filter and type, both 0 there
    virtual const char* RelativePathToFullPath(const char* pFileName, const char* pPathID, CBufferString& fullPath, int nPathFilter = 0, int* pPathType = nullptr) = 0;
    // slot 21 (+0xa8): public Source 2 SDK filesystem.h char-buffer overload. src: server.dll:0x3f12fa, client.dll:0x2b16da
    virtual const char* RelativePathToFullPath(const char* pFileName, const char* pPathID, char* pLocalPath, int localPathBufferSize, int pathFilter = 0, int* pPathType = nullptr) = 0;
    virtual void FsSlot23() = 0;
    virtual void FsSlot24() = 0; // macOS: RemoveFile
    virtual void FsSlot25() = 0; // macOS: RenameFile
    virtual void FsSlot26() = 0;
    virtual void FsSlot27() = 0;
    // slot 28 (+0xe0) src: client.dll:0x180094
    virtual void RemoveFile(const char* pRelativePath, const char* pathID = nullptr) = 0;
    virtual void FsSlot29() = 0; // macOS: CreateDirHierarchyForFile
    // slot 30 (+0xf0) src: client.dll:0x64d295
    virtual void CreateDirHierarchy(const char* path, const char* pathID = nullptr) = 0;
    // slot 31 (+0xf8): public Source 2 SDK filesystem.h. src: server.dll:0x3f129e, client.dll:0x2b167e
    virtual bool IsDirectory(const char* pFileName, const char* pathID = nullptr) = 0;
    virtual void FsSlot32() = 0; // macOS: FileTimeToString
    virtual void FsSlot33() = 0; // macOS: SetBufferSize
    virtual void FsSlot34() = 0; // macOS: IsOk
    virtual void FsSlot35() = 0; // macOS: EndOfFile
    virtual void FsSlot36() = 0; // macOS: ReadLine
    virtual void FsSlot37() = 0; // macOS: FPrintf
    // slot 38 (+0x130) src: client.dll:0x8233c6, server.dll:0x929977; macOS: LoadModule
    virtual int FPrintf(FileHandle_t file, const char* pFormat, ...) = 0;
    virtual void FsSlot39() = 0; // macOS: UnloadModule
    virtual void FsSlot40() = 0; // macOS: FindFirst
    // slot 41 (+0x148) src: client.dll:0x65f3c5, server.dll:0x9482b0; macOS: FindNext
    virtual const char* FindFirst(const char* pWildCard, FileFindHandle_t* pHandle) = 0;
    // slot 42 (+0x150) src: client.dll:0x65f3ec, server.dll:0x9483c7; macOS: FindIsDirectory
    virtual const char* FindNext(FileFindHandle_t* pHandle) = 0;
    // slot 43 (+0x158) src: server.dll:0x9482f5, client.dll:0x88ff85; macOS: FindClose
    virtual bool FindIsDirectory(FileFindHandle_t* pHandle) = 0;
    // slot 44 (+0x160) src: client.dll:0x65f406, server.dll:0x9483e8; macOS: FindFirstEx
    virtual void FindClose(FileFindHandle_t* pHandle) = 0;
    // slot 45 (+0x168) src: client.dll:0x6f70f8, server.dll:0x7372a8; macOS: FindFileAbsoluteList
    virtual const char* FindFirstEx(const char* pWildCard, const char* pPathID, FileFindHandle_t* pHandle) = 0;
    virtual void FsSlot46() = 0;
    virtual void FsSlot47() = 0;
    virtual void FsSlot48() = 0;
    virtual void FsSlot49() = 0;
    virtual void FsSlot50() = 0;
    virtual bool GetCurrentDirectory(CBufferString& directory) = 0;                                              // slot 51 (+0x198) SDK name. src: server.dll:0xbff335
    virtual void FsSlot52() = 0;
    virtual void FsSlot53() = 0;
    virtual void FsSlot54() = 0;
    virtual void FsSlot55() = 0;
    virtual void FsSlot56() = 0;
    virtual void FsSlot57() = 0;
    virtual void FsSlot58() = 0;
    virtual void FsSlot59() = 0;
    virtual void FsSlot60() = 0;
    virtual void FsSlot61() = 0;
    virtual void FsSlot62() = 0;
    virtual void FsSlot63() = 0;
    virtual void FsSlot64() = 0;
    virtual void FsSlot65() = 0;
    virtual void FsSlot66() = 0;
    virtual void FsSlot67() = 0;
    virtual void FsSlot68() = 0;
    virtual void FsSlot69() = 0;
    virtual void FsSlot70() = 0;
    virtual void FsSlot71() = 0;
    virtual void FsSlot72() = 0;
    virtual void FsSlot73() = 0;
    virtual void FsSlot74() = 0;
    virtual void FsSlot75() = 0;
    virtual void FsSlot76() = 0;
    virtual void FsSlot77() = 0;
    virtual void FsSlot78() = 0;
    virtual void FsSlot79() = 0;
    virtual void FsSlot80() = 0;
    virtual void FsSlot81() = 0;
    virtual void FsSlot82() = 0;
    virtual void FsSlot83() = 0; // macOS: Open
    virtual void FsSlot84() = 0; // macOS: Read
    virtual void FsSlot85() = 0; // macOS: ReadFileEx
    virtual void FsSlot86() = 0;
    virtual void FsSlot87() = 0;
    virtual void FsSlot88() = 0;
    virtual void FsSlot89() = 0;
    virtual void FsSlot90() = 0;
    virtual void FsSlot91() = 0;
    virtual void FsSlot92() = 0;
    virtual void FsSlot93() = 0;
    virtual void FsSlot94() = 0; // macOS: ReadToBuffer
    virtual void FsSlot95() = 0;
    virtual void FsSlot96() = 0;
    virtual void FsSlot97() = 0;
    virtual void FsSlot98() = 0;
    // slot 99 (+0x318) src: server.dll:0x948490, guess: that it is this one; macOS: GetPathTime
    virtual void FreeOptimalReadBuffer(void* pBuffer) = 0;
    virtual void FsSlot100() = 0;
    virtual void FsSlot101() = 0; // macOS: EnableWhitelistFileTracking
};

extern IFileSystem* g_pFullFileSystem; // src: client.dll:0x111bc20, server.dll:0x1254320
