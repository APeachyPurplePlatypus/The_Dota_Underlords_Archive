#pragma once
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

class IKeyValuesErrorSpew;
typedef bool (*GetSymbolProc_t)(const char* pKey);

// src: tier1/keyvalues.h (KeyValues1, 0x14 bytes)
#pragma pack(push, 4)
class KeyValues {
public:
    void UsesEscapeSequences(bool state); // src: client.dll:0xc053e0 (sets bit 27 of the flag word at +8)

    bool LoadFromFile(IBaseFileSystem* filesystem, const char* resourceName, const char* pathID = NULL,
                      GetSymbolProc_t pfnEvaluateSymbolProc = NULL, IKeyValuesErrorSpew* pErrorSpew = NULL); // src: client.dll:0xc001d0
    bool LoadFromBuffer(char const* resourceName, const char* pBuffer, IBaseFileSystem* pFileSystem = NULL,
                        const char* pPathID = NULL, GetSymbolProc_t pfnEvaluateSymbolProc = NULL,
                        IKeyValuesErrorSpew* pErrorSpew = NULL, KeyValues* pParent = NULL);             // src: client.dll:0xbff370

private:
    union {
        int m_iValue;
        float m_flValue;
        void* m_pValue;
        char* m_sValue;
    };                                      // +0x00
    uint32_t m_iKeyName : 24;               // +0x08
    uint32_t m_iDataType : 3;
    uint32_t m_bHasEscapeSequences : 1;     // bit 27
    uint32_t m_bAllocatedExternal : 1;
    uint32_t m_bKeySymbolCaseSensitive : 1;
    uint32_t m_bSubKey : 1;
    uint32_t m_bUnused : 1;
    KeyValues* m_pPeer;                     // +0x0c
};
#pragma pack(pop)
static_assert(sizeof(KeyValues) == 0x14, "KeyValues size");

// src: public/tier1/utlstring.h
class CUtlString {
public:
    CUtlString() : m_pString(NULL) {}
    ~CUtlString() {
        if (m_pString) {
            Purge();
        }
    }
    const char* Get() const { return m_pString ? m_pString : ""; }
    int Format(const char* pFormat, ...); // src: client.dll:0xbf6df0
    void Purge();                         // src: client.dll:0xaf4d00

private:
    char* m_pString;
};

void UTIL_DecodeICE(unsigned char* buffer, int size, const unsigned char* key); // src: client.dll:0x79fc30
bool UTIL_ReadEncryptedKVFile(KeyValues* pKV, const char* szFilenameWithoutExtension, const unsigned char* pICEKey);
