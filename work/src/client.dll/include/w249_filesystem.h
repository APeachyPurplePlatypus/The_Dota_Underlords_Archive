#pragma once
// src: public/filesystem.h IBaseFileSystem (Source SDK); slot order as verified by w239_util_kvfile.h
//      (ReadFile slot 14, +0x70 on the IBaseFileSystem sub-object at +8 of g_pFullFileSystem) plus the next
//      declaration, WriteFile, slot 15 (+0x78; client.dll:0xaaecfd call through g_pFullFileSystem+8).
//      Same declarations as w239_util_kvfile.h, extended by WriteFile; do not include both in one TU.
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/tier1/utlbuffer.h"

typedef void* FileHandle_t;
typedef void* (*FSAllocFunc_t)(const char* pszFilename, unsigned nBytes);
enum FileSystemSeek_t { FILESYSTEM_SEEK_HEAD = 0, FILESYSTEM_SEEK_CURRENT, FILESYSTEM_SEEK_TAIL };
typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);

class IAppSystem {
public:
    virtual bool Connect(CreateInterfaceFn factory) = 0;
};

class IBaseFileSystem {
public:
    virtual int Read(void* pOutput, int size, FileHandle_t file) = 0;
    virtual int Write(void const* pInput, int size, FileHandle_t file) = 0;
    virtual FileHandle_t Open(const char* pFileName, const char* pOptions, const char* pathID = 0) = 0;
    virtual void Close(FileHandle_t file) = 0;
    virtual void Seek(FileHandle_t file, int pos, FileSystemSeek_t seekType) = 0;
    virtual unsigned int Tell(FileHandle_t file) = 0;
    virtual unsigned int Size(FileHandle_t file) = 0;
    virtual unsigned int Size(const char* pFileName, const char* pPathID = 0) = 0;
    virtual void Flush(FileHandle_t file) = 0;
    virtual bool Precache(const char* pFileName, const char* pPathID = 0) = 0;
    virtual bool FileExists(const char* pFileName, const char* pPathID = 0) = 0;
    virtual bool IsFileWritable(char const* pFileName, const char* pPathID = 0) = 0;
    virtual bool SetFileWritable(char const* pFileName, bool writable, const char* pPathID = 0) = 0;
    virtual long GetFileTime(const char* pFileName, const char* pPathID = 0) = 0;
    virtual bool ReadFile(const char* pFileName, const char* pPath, CUtlBuffer& buf, int nMaxBytes = 0,
                          int nStartingByte = 0, FSAllocFunc_t pfnAlloc = NULL) = 0; // slot 14 (+0x70)
    virtual bool WriteFile(const char* pFileName, const char* pPath, CUtlBuffer& buf) = 0; // slot 15 (+0x78)
};

class IFileSystem : public IAppSystem, public IBaseFileSystem {};

extern IFileSystem* g_pFullFileSystem; // src: client.dll:0x111bc20
