#pragma once
// i8 2026-11-28: copy of w239_util_kvfile.h with its local KeyValues / CUtlString replaced by the shared classes.
// src: public/filesystem.h, public/tier1/keyvalues.h, public/tier1/utlstring.h (Source SDK interfaces),
//      client.dll:0x79fd30 UTIL_ReadEncryptedKVFile call sites (slot +0x70 ReadFile on the IBaseFileSystem
//      sub-object at +8 of g_pFullFileSystem; FileExists at slot 10 per server.dll:0x72c1eb (same interface)).
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/tier1/utlbuffer.h"

extern "C" {
__declspec(dllimport) void COM_TimestampedLog(const char* pFormat, ...);                          // src: imp:tier0.dll!COM_TimestampedLog
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pszFmt, ...); // src: imp:tier0.dll!LoggingSystem_Log
}

// guess: client-side general log channel (shared by many client systems; real name unknown)
extern int g_nClientLogChannel; // src: client.dll:0x115ac8c

typedef void* FileHandle_t;
typedef void* (*FSAllocFunc_t)(const char* pszFilename, unsigned nBytes);
enum FileSystemSeek_t { FILESYSTEM_SEEK_HEAD = 0, FILESYSTEM_SEEK_CURRENT, FILESYSTEM_SEEK_TAIL };
typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);

class IAppSystem {
public:
    virtual bool Connect(CreateInterfaceFn factory) = 0;
};

// src: public/filesystem.h (slot order verified: Size(handle) slot 7, FileExists slot 10, ReadFile slot 14)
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
};

class IFileSystem : public IAppSystem, public IBaseFileSystem {};

extern IFileSystem* g_pFullFileSystem; // src: client.dll:0x111bc20

// KeyValues / CUtlString: canonical shared declarations (i8 conversion of w239_util_kvfile.h, 2026-11-28)
#include "../../../include/source2/tier1/keyvalues.h"
#include "../../../include/source2/tier1/utlstring.h"

void UTIL_DecodeICE(unsigned char* buffer, int size, const unsigned char* key); // src: client.dll:0x79fc30
bool UTIL_ReadEncryptedKVFile(KeyValues* pKV, const char* szFilenameWithoutExtension, const unsigned char* pICEKey);
